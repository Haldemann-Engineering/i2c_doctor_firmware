idf_component_register(
    SRCS "i2c.c"
    REQUIRES esp_driver_gpio
    PRIV_REQUIRES esp_driver_i2c
    INCLUDE_DIRS "."
)
