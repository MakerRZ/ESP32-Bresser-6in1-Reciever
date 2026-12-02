
#pragma once

#include <cstdint>
#include <vector>

namespace bresser {

struct Result {
  bool valid = false;

  bool battery_valid = false;
  bool battery_ok = false;

  bool wind_valid = false;
  float wind_gust = 0.0f;
  float wind_speed = 0.0f;
  int wind_direction = 0;

  bool temperature_humidity_valid = false;
  float temperature = 0.0f;
  int humidity = 0;

  bool uv_valid = false;
  float uv_index = 0.0f;

  bool rain_valid = false;
  float rain_total = 0.0f;
};

inline Result decode(const std::vector<uint8_t> &x) {
  Result result;

  if (x.size() < 18)
    return result;

  // LFSR-16-Digest prüfen
  uint16_t key = 0x5412;
  uint16_t digest = 0;

  for (int k = 2; k < 17; k++) {
    uint8_t data = x[k];

    for (int i = 7; i >= 0; i--) {
      if ((data >> i) & 1)
        digest ^= key;

      key = (key & 1)
        ? ((key >> 1) ^ 0x8810)
        : (key >> 1);
    }
  }

  uint16_t received_digest =
      ((uint16_t)x[0] << 8) | x[1];

  if (digest != received_digest)
    return result;

  // Zusätzliche Prüfsumme
  uint8_t checksum = 0;

  for (int k = 2; k < 18; k++)
    checksum += x[k];

  if (checksum != 0xFF)
    return result;

  // Sensortyp und Telegrammflags
  uint8_t sensor_type = x[6] >> 4;
  uint8_t flags = x[16] & 0x0F;

  if (sensor_type != 1)
    return result;

  result.valid = true;

  // Batteriestatus
  result.battery_ok = (x[13] >> 1) & 1;
  result.battery_valid = true;

  // Winddaten
  uint8_t iw7 = x[7] ^ 0xFF;
  uint8_t iw8 = x[8] ^ 0xFF;
  uint8_t iw9 = x[9] ^ 0xFF;

  uint8_t gust_1 = iw7 >> 4;
  uint8_t gust_2 = iw7 & 0x0F;
  uint8_t gust_3 = iw8 >> 4;

  uint8_t avg_1 = iw9 >> 4;
  uint8_t avg_2 = iw9 & 0x0F;
  uint8_t avg_3 = iw8 & 0x0F;

  uint8_t dir_1 = (x[10] >> 4) & 0x0F;
  uint8_t dir_2 = x[10] & 0x0F;
  uint8_t dir_3 = (x[11] >> 4) & 0x0F;

  bool wind_valid =
      gust_1 <= 9 && gust_2 <= 9 && gust_3 <= 9 &&
      avg_1 <= 9 && avg_2 <= 9 && avg_3 <= 9 &&
      dir_1 <= 9 && dir_2 <= 9 && dir_3 <= 9;

  if (wind_valid) {
    int gust_raw =
        gust_1 * 100 + gust_2 * 10 + gust_3;

    int avg_raw =
        avg_1 * 100 + avg_2 * 10 + avg_3;

    int direction_raw =
        dir_1 * 100 + dir_2 * 10 + dir_3;

    result.wind_gust = gust_raw * 0.1f;
    result.wind_speed = avg_raw * 0.1f;
    result.wind_direction = direction_raw;
    result.wind_valid = true;
  }

  // Temperatur, Feuchte und UV
  if (flags == 0) {
    uint8_t temp_hundreds = x[12] >> 4;
    uint8_t temp_tens = x[12] & 0x0F;
    uint8_t temp_units = x[13] >> 4;

    uint8_t hum_tens = x[14] >> 4;
    uint8_t hum_units = x[14] & 0x0F;

    bool temp_hum_valid =
        temp_hundreds <= 9 &&
        temp_tens <= 9 &&
        temp_units <= 9 &&
        hum_tens <= 9 &&
        hum_units <= 9;

    if (temp_hum_valid) {
      bool negative = (x[13] >> 3) & 1;

      int temp_raw =
          temp_hundreds * 100 +
          temp_tens * 10 +
          temp_units;

      float temperature =
          (negative ? temp_raw - 1000 : temp_raw) * 0.1f;

      if (temperature < -50.0f)
        temperature = -temp_raw * 0.1f;

      result.temperature = temperature;
      result.humidity = hum_tens * 10 + hum_units;
      result.temperature_humidity_valid = true;
    }

    // UV-Index
    uint8_t uv15 = x[15] ^ 0xFF;
    uint8_t uv16 = (x[16] ^ 0xFF) & 0xF0;

    uint8_t uv_1 = uv15 >> 4;
    uint8_t uv_2 = uv15 & 0x0F;
    uint8_t uv_3 = uv16 >> 4;

    bool uv_valid =
        uv15 <= 0x99 &&
        uv16 <= 0x90 &&
        uv_1 <= 9 &&
        uv_2 <= 9 &&
        uv_3 <= 9;

    if (uv_valid) {
      int uv_raw =
          uv_1 * 100 + uv_2 * 10 + uv_3;

      result.uv_index = uv_raw * 0.1f;
      result.uv_valid = true;
    }
  }

  // Niederschlag
  else if (flags == 1) {
    uint8_t ir12 = x[12] ^ 0xFF;
    uint8_t ir13 = x[13] ^ 0xFF;
    uint8_t ir14 = x[14] ^ 0xFF;

    uint8_t r1 = ir12 >> 4;
    uint8_t r2 = ir12 & 0x0F;
    uint8_t r3 = ir13 >> 4;
    uint8_t r4 = ir13 & 0x0F;
    uint8_t r5 = ir14 >> 4;
    uint8_t r6 = ir14 & 0x0F;

    bool rain_valid =
        r1 <= 9 && r2 <= 9 &&
        r3 <= 9 && r4 <= 9 &&
        r5 <= 9 && r6 <= 9;

    if (rain_valid) {
      int rain_raw =
          r1 * 100000 +
          r2 * 10000 +
          r3 * 1000 +
          r4 * 100 +
          r5 * 10 +
          r6;

      result.rain_total = rain_raw * 0.1f;
      result.rain_valid = true;
    }
  }

  return result;
}

}  // namespace bresser
