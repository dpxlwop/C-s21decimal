#include "decimal_internal.h"

#define MIN_SCALE 0
#define MAX_SCALE 28

int s21_set_scale(s21_decimal* value, int scale) {
  if (scale < MIN_SCALE) return -1;

  int diff = 0;

  if (scale > MAX_SCALE) {
    diff = scale - MAX_SCALE;
    scale = 28;
  }

  value->bits[3] &= ~(0xFF << 16);
  value->bits[3] |= ((scale & 0xFF) << 16);

  return diff;
}

int s21_get_scale(s21_decimal value) {
  int scale = 0;
  scale = (value.bits[3] >> 16) & 0xFF;
  if ((value.bits[3] & 0xFFFF) != 0) scale = -1;
  if ((value.bits[3] & 0x7F000000) != 0) scale = -1;
  return scale;
}