idf_component_register(
    SRCS "nvm.c"
    PRIV_REQUIRES nvs_flash
    INCLUDE_DIRS "."
)
