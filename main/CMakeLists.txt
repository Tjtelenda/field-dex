idf_component_register(SRCS "main.c" "gbcore.c" "apu/minigb_apu.c" INCLUDE_DIRS "." REQUIRES esp_adc spi_flash esp_partition espressif__esp-dsp driver esp_timer espressif__esp-sr espressif__esp_codec_dev esp_psram mbedtls esp_wifi esp_event esp_netif esp_hw_support nvs_flash)
target_compile_options(${COMPONENT_LIB} PRIVATE -Os)
