#include "3ds/gfx.h"
#include "3ds/os.h"
#include "3ds/services/hid.h"
#include "3ds/services/ptmu.h"
#include <3ds.h>
#include <string.h>
#include <stdio.h>

int main() {
	gfxInitDefault();
	consoleInit(GFX_BOTTOM, NULL);
	gfxSetDoubleBuffering(GFX_TOP, false);
	gspLcdInit();
	ptmuInit();

	gfxSet3D(true);
	u16 w, h;
	u8* left  = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, &w, &h);
	u8* right = gfxGetFramebuffer(GFX_TOP, GFX_RIGHT, &w, &h);
	memset(left, 0x00, w * h * 3);
	memset(right, 0xFF, w * h * 3);
	gfxFlushBuffers();
	gfxSwapBuffers();

	u64 lastToggle = osGetTime();
	bool ledOff = false;
	const u64 interval = 1000; // ms

	while (aptMainLoop()) {
		hidScanInput();

		u8 bat, charging, pm;

		PTMU_GetBatteryLevel(&bat);
		PTMU_GetBatteryChargeState(&charging);
		PTMU_GetPedometerState(&pm);

		float slider = osGet3DSliderState();

		u32 kdown = hidKeysDown();
		u32 kheld = hidKeysHeld();

		if (kdown & KEY_START) break;

		printf("D:0x%02lX H:0x%02lX  ", (unsigned long)kdown, (unsigned long)kheld);
		printf("%.2f %d/5 %d %d\n", slider, bat, charging, pm);

		u64 now = osGetTime();

		if (now - lastToggle >= interval) {
			ledOff = !ledOff;
			GSPLCD_SetLedForceOff(ledOff);
			lastToggle = now;	
		}

		gspWaitForVBlank();
	}
	ptmuExit();
	gspLcdExit();
	gfxExit();
	return 0;
}
