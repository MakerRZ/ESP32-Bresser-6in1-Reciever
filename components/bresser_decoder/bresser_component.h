
#pragma once

#include <vector>

#include "esphome/core/component.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/binary_sensor/binary_sensor.h"

#include "bresser_decoder.h"

namespace bresser {

class BresserComponent : public esphome::Component {
 public:
  void set_temperature_sensor(esphome::sensor::Sensor *s) {
    temperature_sensor_ = s;
  }

  void set_humidity_sensor(esphome::sensor::Sensor *s) {
    humidity_sensor_ = s;
  }

  void set_wind_speed_sensor(esphome::sensor::Sensor *s) {
    wind_speed_sensor_ = s;
  }

  void set_wind_gust_sensor(esphome::sensor::Sensor *s) {
    wind_gust_sensor_ = s;
  }

  void set_wind_direction_sensor(esphome::sensor::Sensor *s) {
    wind_direction_sensor_ = s;
  }

  void set_rain_sensor(esphome::sensor::Sensor *s) {
    rain_sensor_ = s;
  }

  void set_uv_sensor(esphome::sensor::Sensor *s) {
    uv_sensor_ = s;
  }

  void set_battery_sensor(esphome::binary_sensor::BinarySensor *s) {
    battery_sensor_ = s;
  }

  void decode(const std::vector<uint8_t> &packet) {
    auto data = bresser::decode(packet);

    if (!data.valid)
      return;

    if (data.battery_valid && battery_sensor_ != nullptr)
      battery_sensor_->publish_state(!data.battery_ok);

    if (data.wind_valid) {
      if (wind_gust_sensor_ != nullptr)
        wind_gust_sensor_->publish_state(data.wind_gust);

      if (wind_speed_sensor_ != nullptr)
        wind_speed_sensor_->publish_state(data.wind_speed);

      if (wind_direction_sensor_ != nullptr)
        wind_direction_sensor_->publish_state(data.wind_direction);
    }

    if (data.temperature_humidity_valid) {
      if (temperature_sensor_ != nullptr)
        temperature_sensor_->publish_state(data.temperature);

      if (humidity_sensor_ != nullptr)
        humidity_sensor_->publish_state(data.humidity);
    }

    if (data.uv_valid && uv_sensor_ != nullptr)
      uv_sensor_->publish_state(data.uv_index);

    if (data.rain_valid && rain_sensor_ != nullptr)
      rain_sensor_->publish_state(data.rain_total);
  }

 protected:
  esphome::sensor::Sensor *temperature_sensor_{nullptr};
  esphome::sensor::Sensor *humidity_sensor_{nullptr};
  esphome::sensor::Sensor *wind_speed_sensor_{nullptr};
  esphome::sensor::Sensor *wind_gust_sensor_{nullptr};
  esphome::sensor::Sensor *wind_direction_sensor_{nullptr};
  esphome::sensor::Sensor *rain_sensor_{nullptr};
  esphome::sensor::Sensor *uv_sensor_{nullptr};

  esphome::binary_sensor::BinarySensor *battery_sensor_{nullptr};
};

}  // namespace bresser
