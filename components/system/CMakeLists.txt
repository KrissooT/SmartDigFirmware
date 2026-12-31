idf_component_register(
    SRCS "src/SystemManager.cpp"
         "src/SystemConfig.cpp"
         "src/I2CManager.cpp"
         
    INCLUDE_DIRS "include"

    REQUIRES
    esp_driver_i2c
    sensors
)