#include "config.h"
#include "wifi_portal.h"
#include "display.h"
#include "calib.h"
#include "sensor.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

static WebServer server(80);
static DNSServer dns;

static const char HTML_PAGE[] = R"html(
<!DOCTYPE html><html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>H2Know Setup</title>
<style>
  body{font-family:sans-serif;max-width:420px;margin:30px auto;padding:0 16px}
  .dist{font-size:56px;font-weight:bold;text-align:center;margin:12px 0}
  .unit{text-align:center;color:#888;margin-bottom:16px}
  .saved{background:#f0f4f8;border-radius:8px;padding:10px;margin:12px 0}
  .btn{display:block;width:100%;padding:14px;margin:8px 0;font-size:16px;
       border:none;border-radius:8px;cursor:pointer;color:#fff;box-sizing:border-box}
  .blue{background:#0d6efd}.green{background:#198754}
</style>
</head>
<body>
<h2>H2Know Calibration</h2>
<p>Position the sensor, then set the values.</p>
<div class="dist" id="d">–</div>
<div class="unit">mm (live)</div>
<div class="saved">
  Tank empty saved: <b>%EMPTY%</b> mm<br>
  Tank full saved:  <b>%FULL%</b> mm
</div>
<form action="/set_empty"><button class="btn blue">Set EMPTY (sensor far from water)</button></form>
<form action="/set_full"><button class="btn blue">Set FULL (sensor close to water)</button></form>
<hr>
<form action="/done"><button class="btn green">Done – turn off WiFi</button></form>
<script>
setInterval(()=>{
  fetch('/dist').then(r=>r.text()).then(v=>{
    document.getElementById('d').textContent=v;
  }).catch(()=>{});
},500);
</script>
</body></html>
)html";

static void handleRoot() {
    String page = HTML_PAGE;
    page.replace("%EMPTY%", String(tankEmpty));
    page.replace("%FULL%",  String(tankFull));
    server.send(200, "text/html", page);
}

static void handleSetEmpty() {
    tankEmpty = readDist();
    saveCalib();
    Serial.printf("tankEmpty = %d mm\n", tankEmpty);
    server.sendHeader("Location", "/");
    server.send(303);
}

static void handleSetFull() {
    tankFull = readDist();
    saveCalib();
    Serial.printf("tankFull = %d mm\n", tankFull);
    server.sendHeader("Location", "/");
    server.send(303);
}

static void handleDone() {
    server.send(200, "text/html",
        "<h2>Saved!</h2><p>ESP is starting measurement mode.</p>");
    portalDone = true;
}

static void handleDist() {
    server.send(200, "text/plain", String(readDist()));
}

static void handleCaptive() {
    server.sendHeader("Location", "http://192.168.4.1/");
    server.send(302);
}

void runSetupPortal() {
    portalDone = false;

    WiFi.mode(WIFI_AP);
    WiFi.setTxPower(WIFI_POWER_2dBm);
    WiFi.softAP("H2Know-Setup");
    delay(200);

    dns.start(53, "*", WiFi.softAPIP());

    server.on("/",           handleRoot);
    server.on("/set_empty",  handleSetEmpty);
    server.on("/set_full",   handleSetFull);
    server.on("/done",       handleDone);
    server.on("/dist",       handleDist);
    server.on("/hotspot-detect.html", handleCaptive);
    server.on("/generate_204",        handleCaptive);
    server.on("/connecttest.txt",     handleCaptive);
    server.onNotFound(handleCaptive);
    server.begin();

    Serial.print("AP started, IP: ");
    Serial.println(WiFi.softAPIP());

    unsigned long start    = millis();
    unsigned long lastDisp = 0;

    while (!portalDone && (millis() - start < PORTAL_TIMEOUT_MS)) {
        dns.processNextRequest();
        server.handleClient();
        if (millis() - lastDisp > 1000) {
            int secsLeft = (PORTAL_TIMEOUT_MS - (millis() - start)) / 1000;
            showSetupDisplay(secsLeft);
            lastDisp = millis();
        }
    }

    dns.stop();
    server.stop();
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
    Serial.println("WiFi off – starting measurement mode.");
}
