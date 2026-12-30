idf_component_register(
    SRCS
        "drivers/bno055/BNO055Driver.cpp"

    INCLUDE_DIRS
        "include"
        "drivers/bno055"

    REQUIRES
        esp_driver_i2c
        esp_timer
        system
)