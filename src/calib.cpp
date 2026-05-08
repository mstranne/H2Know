#include "calib.h"
#include "config.h"
#include <Preferences.h>

static Preferences prefs;

void saveCalib() {
    prefs.begin("calib", false);
    prefs.putUShort("empty", tankEmpty);
    prefs.putUShort("full",  tankFull);
    prefs.end();
}

void loadCalib() {
    prefs.begin("calib", false);
    tankEmpty = prefs.getUShort("empty", 800);
    tankFull  = prefs.getUShort("full",  100);
    prefs.end();
}
