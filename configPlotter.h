#pragma once
#include "Koordinaten.h"

const float offsetX = -10;
const float offsetY = 17;

const float laengeA = 15.5;
const float laengeB = 16.5;

const float phiOffsetX = 13 * M_PI / 180;
const float phiOffsetY = -43 * M_PI / 180;

const float faktW2S_X = 180.0 / M_PI * 58.0/10.0 *200.0 / 360.0;
const float faktW2S_Y = 180.0 / M_PI * 40.0/10.0 *200.0 / 360.0;

const int pollreihenfolge[8] = {1,1,0,-1,-1,-1,0,1};

const int up   = 2;
const int down = 1;
const int stay = 0;


const Koordinaten ursprung(0,0,0);
