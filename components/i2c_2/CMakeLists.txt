idf_component_register(
    SRCS "i2c_2.c"
    REQUIRES esp_driver_gpio
    PRIV_REQUIRES esp_driver_i2c
    INCLUDE_DIRS "."
)
