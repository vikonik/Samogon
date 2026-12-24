#ifndef SCR_SETTINGS_H
#define SCR_SETTINGS_H

#include "app_types.h"
#include "../Encoder/encoder_hw.h"

void renderSettingsScreen(const SystemState_t* st, bool fullRedraw);
void handleSettingsEncoder(SystemState_t* st, int8_t delta, BtnEvent_t btn);

#endif
