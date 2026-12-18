#ifndef SIMPLE_STM32G0XX_SPI
#define SIMPLE_STM32G0XX_SPI


#include <stdint.h>
#include <stdbool.h>
#include "simple_stm32g0xx.h"


#define SIMPLE_SPI1_BASE        (SIMPLE_PERI_BASE + 0x00013000UL)
#define SIMPLE_SPI2_BASE        (SIMPLE_PERI_BASE + 0x00003800UL)
#define SIMPLE_SPI1             ((simple_spi_typeDef *) SIMPLE_SPI1_BASE)
#define SIMPLE_SPI2             ((simple_spi_typeDef *) SIMPLE_SPI2_BASE)


/* helper types */
typedef enum
{
    simple_spi_firstbit_msb = 0,
    simple_spi_firstbit_lsb = 1
} simple_spi_firstBit;

typedef enum
{
    simple_spi_prescaler_2   = 0,
    simple_spi_prescaler_4   = 1,
    simple_spi_prescaler_8   = 2,
    simple_spi_prescaler_16  = 3,
    simple_spi_prescaler_32  = 4,
    simple_spi_prescaler_64  = 5,
    simple_spi_prescaler_128 = 6,
    simple_spi_prescaler_256 = 7
} simple_spi_prescaler;

typedef enum
{
    simple_spi_cpol_low  = 0,
    simple_spi_cpol_high = 1
} simple_spi_cpol;

typedef enum
{
    simple_spi_cpha_rising  = 0,
    simple_spi_cpha_falling = 1
} simple_spi_cpha;


/* typedef */
typedef struct
{
  volatile uint32_t CR1;
  volatile uint32_t CR2;
  volatile uint32_t SR;
  volatile uint32_t DR;
  volatile uint32_t CRCPR;
  volatile uint32_t RXCRCR;
  volatile uint32_t TXCRCR;
  volatile uint32_t I2SCFGR;
  volatile uint32_t I2SPR;
} simple_spi_typeDef;

/* config struct */
typedef struct
{
    bool interrupts_enable;
    uint8_t frame_size;
    bool half_duplex;
    simple_spi_firstBit first_bit;
    simple_spi_prescaler prescaler;
    simple_spi_cpol cpol;
    simple_spi_cpha cpha;
} simple_spi_config_t;


/* functions */
simple_returnStatus simple_spi_configure(volatile simple_spi_typeDef*, simple_spi_config_t*);
void simple_spi_enableDisable(volatile simple_spi_typeDef*, bool);


#endif
