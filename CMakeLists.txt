if(ESP_PLATFORM)
    idf_component_register(
        SRCS "mma845x.c" "port/ESP/mma845x_esp.c"
        INCLUDE_DIRS "include" "port/ESP/include"
        REQUIRES esp_driver_i2c
    )
elseif(TARGET stm32cubemx)
    add_library(mma845x STATIC mma845x.c port/STM/mma845x_stm.c)
    target_include_directories(mma845x PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/port/STM/include)
    target_link_libraries(mma845x PUBLIC stm32cubemx)
else()
    add_library(mma845x STATIC mma845x.c)
    target_include_directories(mma845x PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
endif()