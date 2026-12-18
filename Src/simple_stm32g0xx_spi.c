#include "stm32g031xx.h"
#include "simple_stm32g0xx_spi.h"


simple_returnStatus simple_spi_configure(volatile simple_spi_typeDef* spix, simple_spi_config_t* config)
{
    // TODO use assert instead and write more asserts
    if (config->frame_size < 4 || config->frame_size > 16)
        return simple_ERR;

    // TODO wait for transactions to finish before stopping SPI
    // disable SPI
    bool reenable = (spix->CR1 & SPI_CR1_SPE) ? true : false;
    spix->CR1 &= ~SPI_CR1_SPE;

    // TODO: currently this config assumes master mode, so SSM is used and slave mode is ignored. change it
    spix->CR1 |= SPI_CR1_MSTR | SPI_CR1_SSM;
    spix->CR1 |= SPI_CR1_SSI;   // needs to be kept high to avoid mode fault


    /* main config part start */
    if (config->half_duplex == true)
        spix->CR1 |= SPI_CR1_BIDIMODE;
    else
        spix->CR1 &= ~SPI_CR1_BIDIMODE;

    if (config->first_bit == simple_spi_firstbit_lsb)
        spix->CR1 |= SPI_CR1_LSBFIRST;
    else
        spix->CR1 &= ~SPI_CR1_LSBFIRST;

    // frame size
    spix->CR2 &= ~SPI_CR2_DS_Msk;
    spix->CR2 |= (config->frame_size) << SPI_CR2_DS_Pos;

    // prescaler
    // NOTE - this divides fPCLK
    spix->CR1 &= ~SPI_CR1_BR_Msk;
    spix->CR1 |= (config->prescaler) << SPI_CR1_BR_Pos;

    if (config->cpol == simple_spi_cpol_low)
        spix->CR1 &= ~SPI_CR1_CPOL;
    else
        spix->CR1 |= SPI_CR1_CPOL;
    if (config->cpha == simple_spi_cpha_rising)
        spix->CR1 &= ~SPI_CR1_CPHA;
    else
        spix->CR1 |= SPI_CR1_CPHA;

    if (config->interrupts_enable == true)
        spix->CR2 |= SPI_CR2_TXEIE | SPI_CR2_RXNEIE | SPI_CR2_ERRIE;
    else
        spix->CR2 &= ~(SPI_CR2_TXEIE | SPI_CR2_RXNEIE | SPI_CR2_ERRIE);


    if (reenable)
        spix->CR1 |= SPI_CR1_SPE;

    return simple_OK;
}

void simple_spi_enableDisable(volatile simple_spi_typeDef* spix, bool enable)
{
    if (enable)
        spix->CR1 |= SPI_CR1_SPE;
    else
        spix->CR1 &= ~SPI_CR1_SPE;
}
