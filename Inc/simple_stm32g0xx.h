#ifndef SIMPLE_STM32G0XX_H
#define SIMPLE_STM32G0XX_H


#ifndef STM32G031xx
#error "STM32G031xx not defined"
#endif


#include "simple_generic.h"
#include <stdbool.h>
#include <stdint.h>
#include <assert.h>


#define SIMPLE_OSCILLATOR_LSESPEED          32768UL

#define SIMPLE_PERI_BASE                    (0x40000000UL)
#define SIMPLE_IO_BASE                      (0x40000000UL)

#define SIMPLE_AHBPERI_BASE                 (SIMPLE_PERI_BASE + 0x00020000UL)

#define SIMPLE_GPIOA_BASE                   (SIMPLE_IO_BASE + 0x00000000UL)
#define SIMPLE_GPIOB_BASE                   (SIMPLE_IO_BASE + 0x00000400UL)
#define SIMPLE_GPIOC_BASE                   (SIMPLE_IO_BASE + 0x00000800UL)
#define SIMPLE_GPIOD_BASE                   (SIMPLE_IO_BASE + 0x00000C00UL)
#define SIMPLE_GPIOF_BASE                   (SIMPLE_IO_BASE + 0x00001400UL)

#define SIMPLE_GPIOA                        ((simple_gpio_typeDef*) SIMPLE_GPIOA_BASE)
#define SIMPLE_GPIOB                        ((simple_gpio_typeDef*) SIMPLE_GPIOB_BASE)
#define SIMPLE_GPIOC                        ((simple_gpio_typeDef*) SIMPLE_GPIOC_BASE)
#define SIMPLE_GPIOD                        ((simple_gpio_typeDef*) SIMPLE_GPIOD_BASE)
#define SIMPLE_GPIOF                        ((simple_gpio_typeDef*) SIMPLE_GPIOF_BASE)

#define SIMPLE_EXTI_BASE                    (SIMPLE_AHBPERI_BASE + 0x00001800UL)
#define SIMPLE_EXTI                         ((simple_exti_typeDef*) SIMPLE_EXTI_BASE)
#define SIMPLE_EXTI_EXTICR_Pos(line)        ((line % 4) * 8)
#define SIMPLE_EXTI_EXTICR_Msk(line)        ((uint32_t) (0xFFU << (line % 4)))


/* available clocks */
typedef enum
{
    simple_LSE = 0,
    simple_LSI = 1,
    simple_HSE = 2,
    simple_HSI = 3,
} simple_clock;

/* config */
typedef struct
{
    bool enable;
    bool bypassEnable;
} simple_clock_lseConfig_t;


/* rtc */
typedef struct
{
    bool enable;
    simple_clock source;
    // bool enableAlarmA; TODO: alarms
    // bool enableAlarmB;
    uint8_t startDate[6];  // expected in string format "DDMMYY"
    uint8_t startTime[6];  // expected in string format "HHMMSS"
} simple_rtc_config_t;

typedef struct
{
    uint8_t date[6];    // expected in string format "DDMMYY"
    uint8_t time[6];    // expected in string format "HHMMSS"
} simple_rtc_currentTime;


/* gpio */
typedef enum
{
    simple_gpio_mode_analog = 0,
    simple_gpio_mode_input  = 1,
    simple_gpio_mode_output = 2,
    simple_gpio_mode_alt    = 3
} simple_gpio_mode;

typedef enum
{
    simple_gpio_out_od       = 0,
    simple_gpio_out_pushpull = 1
} simple_gpio_out;

typedef enum
{
    simple_gpio_speed_vlow  = 0,
    simple_gpio_speed_low   = 1,
    simple_gpio_speed_high  = 2,
    simple_gpio_speed_vhigh = 3
} simple_gpio_speed;

typedef enum
{
    simple_gpio_pupd_none = 0,
    simple_gpio_pupd_pu   = 1,
    simple_gpio_pupd_pd   = 2
} simple_gpio_pupd;

typedef struct
{
    // TODO: decide what's needed in the config struct
    // NOTE! open-drain output = NO PULL-DOWN ALLOWED, only pull-up
    //       EXCEPT in alt func mode, then pd is allowed?
    // NOTE! in analog mode, output mode isn't selectable and pupd is set to NONE
    simple_gpio_mode mode;
    simple_gpio_out outputType;
    simple_gpio_speed speed;
    simple_gpio_pupd pupd;
    uint8_t pin;
} simple_gpio_config_t;

typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFRL;
    volatile uint32_t AFRH;
    volatile uint32_t BRR;
} simple_gpio_typeDef;


/* EXTI */
typedef struct
{
    volatile uint32_t RTSR1;
    volatile uint32_t FTSR1;
    volatile uint32_t SWIER1;
    volatile uint32_t RPR1;
    volatile uint32_t FPR1;
             uint32_t RESERVED1[19];
    volatile uint32_t EXTICR[4];
             uint32_t RESERVED4[4];
    volatile uint32_t IMR1;
    volatile uint32_t EMR1;
} simple_exti_typeDef;

typedef struct
{
    uint8_t pin;
    uint8_t port;
    bool risingTrigger_enable;
    bool fallingTrigger_enable;
    bool interrupt_enable;
    bool event_enable;
} simple_exti_config_t;


/* clock functions */
simple_returnStatus simple_clock_configureLse(simple_clock_lseConfig_t*);

/* RTC functions */
simple_returnStatus simple_rtc_configure(simple_rtc_config_t*);
void simple_rtc_writeProtectionDisable(void);
void simple_rtc_writeProtectionEnable(void);
void simple_rtc_getTime(simple_rtc_currentTime*);

/* GPIO functions */
simple_returnStatus simple_gpio_configure(volatile simple_gpio_typeDef*, simple_gpio_config_t*);
void simple_gpio_portEnableDisable(uint8_t, bool);
void simple_gpio_portReset(uint8_t);

/* EXTI functions */
simple_returnStatus simple_exti_configure(simple_exti_config_t* config);


#endif
