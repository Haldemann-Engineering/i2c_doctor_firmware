idf_component_register(
    SRCS "hspi.c"
    REQUIRES esp_driver_gpio
    PRIV_REQUIRES esp_driver_spi
    INCLUDE_DIRS "."
)
