#pragma once

#define PI 3.1415926535898
#define PI2 (PI*2)

#define FMX 384
#define FMY 448
#define FX 32
#define FY 16

#define POWER_MAX 400
#define OXYGEN_MAX 64
#define HYDROGEN_MAX 384

#define STAGE_NUM 6
const int STAGE_EXTRA = STAGE_NUM;
#define OBJECT_NUM_MAX 11
#define OBCHILD_MAX 11

#define OPTION_MAX 4
#define HOMING_LENGTH 20
#define MAIN_SHOT_MAX 20
#define WEAPON_SHOT_MAX (OPTION_MAX*HOMING_LENGTH)
#define SHOT00_MAX 40
#define SHOT02_MAX 40
#define SHOT10_MAX 40
#define SHOT12_MAX 40
#define SHOT22_MAX 16

#define BULLET_GROUPS 3
#define BULLET_GROUP_SIZE 1000
#define BULLET_MAX (BULLET_GROUPS*BULLET_GROUP_SIZE)
#define BULLET_GRAPH_MAX 30
#define BULLET_RADIUS_MAX 40
#define BUBBLE_MAX 32
#define ENEMY_MAX 80
#define ITEM_MAX 100
#define EFFECT_MAX 50
#define BOMB_EFFECT_MAX 30

const int CHARGE_TIME = 40;
const int SPELL_RESULT_TIME = 160;
const int CLEAR_BONUS_TIME = 180;

const int KONOHA_MARGIN = 200;
const int BIWA_COLUMN_SPACING = 30;
const int ARROW_SPACING = 26;

#define ENEMY_PATTERN_MAX 150
#define SHOT_KND_MAX 200
const int ENEMY_HOLD = 0;
const int BULLET_HOLD = 25;

const int BULLET_ILLUSION = 22;
const int BULLET_HEXAGRAM = 25;
const int BULLET_BLACK_STONE = 27;
const int BULLET_WHITE_STONE = 28;
const int BULLET_TRANSFER_RING = 29;
const int BULLET_ALLY = 32;

#define PAD_MAX 16
#define SE_MAX 100
const int SEQUENCE_LENGTH = 1024;

const int SPELL_RECORDS = 160;

#include "struct.h"
