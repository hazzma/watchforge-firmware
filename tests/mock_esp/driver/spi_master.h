#ifndef MOCK_SPI_MASTER_H
#define MOCK_SPI_MASTER_H
#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"

#define SPI2_HOST 1
#define SPI_DMA_CH_AUTO 3
#define SPICOMMON_BUSFLAG_MASTER 1
#define SPICOMMON_BUSFLAG_GPIO_PINS 2
#define SPICOMMON_BUSFLAG_QUAD 4
#define SPI_DEVICE_HALFDUPLEX 1
#define SPI_TRANS_MODE_QIO 1
#define SPI_TRANS_USE_TXDATA 2
#define SPI_TRANS_VARIABLE_CMD 4
#define SPI_TRANS_VARIABLE_ADDR 8
#define SPI_TRANS_VARIABLE_DUMMY 16

typedef struct spi_device_t *spi_device_handle_t;
typedef struct spi_transaction_t {
    uint32_t flags;
    uint16_t cmd;
    uint64_t addr;
    size_t length;
    const void *tx_buffer;
    uint8_t tx_data[4];
    void *user;
} spi_transaction_t;

typedef struct {
    spi_transaction_t base;
    uint8_t command_bits;
    uint8_t address_bits;
    uint8_t dummy_bits;
} spi_transaction_ext_t;

typedef struct {
    int sclk_io_num;
    int data0_io_num;
    int data1_io_num;
    int data2_io_num;
    int data3_io_num;
    int quadwp_io_num;
    int quadhd_io_num;
    int data4_io_num;
    int data5_io_num;
    int data6_io_num;
    int data7_io_num;
    int max_transfer_sz;
    uint32_t flags;
} spi_bus_config_t;

typedef struct {
    uint8_t command_bits;
    uint8_t address_bits;
    uint8_t dummy_bits;
    uint8_t mode;
    int clock_speed_hz;
    int spics_io_num;
    uint32_t flags;
    int queue_size;
    void (*post_cb)(spi_transaction_t *trans);
} spi_device_interface_config_t;

esp_err_t spi_bus_initialize(int host, const spi_bus_config_t *cfg, int dma);
esp_err_t spi_bus_add_device(int host, const spi_device_interface_config_t *cfg, spi_device_handle_t *out);
esp_err_t spi_device_get_actual_freq(spi_device_handle_t dev, int *freq_khz);
esp_err_t spi_device_polling_transmit(spi_device_handle_t dev, spi_transaction_t *trans);
esp_err_t spi_device_queue_trans(spi_device_handle_t dev, spi_transaction_t *trans, TickType_t ticks);
esp_err_t spi_device_get_trans_result(spi_device_handle_t dev, spi_transaction_t **out, TickType_t ticks);
#endif
