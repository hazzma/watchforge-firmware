file(GLOB_RECURSE UI_SRCS "ui/*.c")

idf_component_register(
    SRCS
        "main.c"
        "display_co5300.c"
        "touch_cst9217.c"
        "max17048.c"
        "lsm6dso.c"
        "ui_integration.c"
        "wifi_manager.c"
        "ble_manager.c"
        "pwr_manager.c"
        "diag_cli.c"
        ${UI_SRCS}
    INCLUDE_DIRS
        "."
        "ui"
        "ui/fonts"
        "ui/images"
    REQUIRES
        driver
        esp_driver_usb_serial_jtag
        esp_lcd
        vfs
        esp_timer
        freertos
        lvgl
        esp_psram
        esp_common
        nvs_flash
        esp_wifi
        esp_event
        esp_netif
        esp_pm
        bt
)
 