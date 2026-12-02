
import esphome.codegen as cg
import esphome.config_validation as cv

from esphome.components import sensor, binary_sensor
from esphome.const import (
    CONF_ID,
    DEVICE_CLASS_TEMPERATURE,
    DEVICE_CLASS_HUMIDITY,
    DEVICE_CLASS_WIND_SPEED,
    DEVICE_CLASS_PRECIPITATION,
    DEVICE_CLASS_BATTERY,
    STATE_CLASS_MEASUREMENT,
    STATE_CLASS_TOTAL_INCREASING,
)

DEPENDENCIES = []
AUTO_LOAD = ["sensor", "binary_sensor"]

bresser_ns = cg.esphome_ns.namespace("bresser")
BresserComponent = bresser_ns.class_("BresserComponent", cg.Component)


CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(BresserComponent),

        cv.Required("temperature"): sensor.sensor_schema(
            unit_of_measurement="°C",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_TEMPERATURE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),

        cv.Required("humidity"): sensor.sensor_schema(
            unit_of_measurement="%",
            accuracy_decimals=0,
            device_class=DEVICE_CLASS_HUMIDITY,
            state_class=STATE_CLASS_MEASUREMENT,
        ),

        cv.Required("wind_speed"): sensor.sensor_schema(
            unit_of_measurement="m/s",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),

        cv.Required("wind_gust"): sensor.sensor_schema(
            unit_of_measurement="m/s",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),

        cv.Required("wind_direction"): sensor.sensor_schema(
            unit_of_measurement="°",
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),

        cv.Required("rain_total"): sensor.sensor_schema(
            unit_of_measurement="mm",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_PRECIPITATION,
            state_class=STATE_CLASS_TOTAL_INCREASING,
        ),

        cv.Required("uv_index"): sensor.sensor_schema(
            unit_of_measurement="UV index",
            accuracy_decimals=1,
            state_class=STATE_CLASS_MEASUREMENT,
        ),

        cv.Required("battery_low"): binary_sensor.binary_sensor_schema(
            device_class=DEVICE_CLASS_BATTERY,
        ),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    cg.add_global(
        cg.RawStatement(
            '#include "esphome/components/bresser_decoder/bresser_component.h"'
        )
    )

    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    sens = await sensor.new_sensor(config["temperature"])
    cg.add(var.set_temperature_sensor(sens))

    sens = await sensor.new_sensor(config["humidity"])
    cg.add(var.set_humidity_sensor(sens))

    sens = await sensor.new_sensor(config["wind_speed"])
    cg.add(var.set_wind_speed_sensor(sens))

    sens = await sensor.new_sensor(config["wind_gust"])
    cg.add(var.set_wind_gust_sensor(sens))

    sens = await sensor.new_sensor(config["wind_direction"])
    cg.add(var.set_wind_direction_sensor(sens))

    sens = await sensor.new_sensor(config["rain_total"])
    cg.add(var.set_rain_sensor(sens))

    sens = await sensor.new_sensor(config["uv_index"])
    cg.add(var.set_uv_sensor(sens))

    binary = await binary_sensor.new_binary_sensor(config["battery_low"])
    cg.add(var.set_battery_sensor(binary))
