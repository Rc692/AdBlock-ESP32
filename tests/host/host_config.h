#pragma once

#include "Arduino.h"
#include "LittleFS.h"
#include "../../fs_persistence.h"

extern bool gLittleFsReady;
extern void *gFsMutex;
static const uint32_t portMAX_DELAY = 0xffffffffu;
inline int xSemaphoreTake(void *, uint32_t) { return 1; }
inline int xSemaphoreGive(void *) { return 1; }
