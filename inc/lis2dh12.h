/*
 * lis2dh12.h
 *
 *  Created on: 08 may. 2026
 *      Author: Ludo
 */

#ifndef __LIS2DH12_H__
#define __LIS2DH12_H__

#ifndef LIS2DH12_DRIVER_DISABLE_FLAGS_FILE
#include "lis2dh12_driver_flags.h"
#endif
#include "error.h"
#include "types.h"

/*** LIS2DH12 structures ***/

/*!******************************************************************
 * \enum LIS2DH12_status_t
 * \brief LIS2DH12 error codes.
 *******************************************************************/
typedef enum {
    // Driver errors.
    LIS2DH12_SUCCESS = 0,
    LIS2DH12_ERROR_NULL_PARAMETER,
    LIS2DH12_ERROR_REGISTER_ADDRESS,
    LIS2DH12_ERROR_INTERRUPT,
    LIS2DH12_ERROR_INTERRUPT_THRESHOLD,
    // Low level drivers errors.
    LIS2DH12_ERROR_HW_FUNCTION_NOT_IMPLEMENTED,
    LIS2DH12_ERROR_BASE_I2C = ERROR_BASE_STEP,
    // Last base value.
    LIS2DH12_ERROR_BASE_LAST = (LIS2DH12_ERROR_BASE_I2C + LIS2DH12_DRIVER_I2C_ERROR_BASE_LAST)
} LIS2DH12_status_t;

/*!******************************************************************
 * \enum LIS2DH12_odr_t
 * \brief LIS2DH12 output data rates list.
 *******************************************************************/
typedef enum {
    LIS2DH12_ODR_OFF = 0b0000,
    LIS2DH12_ODR_1HZ = 0b0001,
    LIS2DH12_ODR_10HZ = 0b0010,
    LIS2DH12_ODR_25HZ = 0b0011,
    LIS2DH12_ODR_50HZ = 0b0100,
    LIS2DH12_ODR_100HZ = 0b0101,
    LIS2DH12_ODR_200HZ = 0b0110,
    LIS2DH12_ODR_400HZ = 0b0111,
    LIS2DH12_ODR_1620HZ = 0b1000,
    LIS2DH12_ODR_1344HZ = 0b1001,
    LIS2DH12_ODR_5376HZ = 0b1001,
    LIS2DH12_ODR_LAST
} LIS2DH12_odr_t;

/*!******************************************************************
 * \enum LIS2DH12_interrupt_t
 * \brief LIS2DH12 interrupts list.
 *******************************************************************/
typedef enum {
    LIS2DH12_INTERRUPT_INT1 = 0,
    LIS2DH12_INTERRUPT_INT2,
    LIS2DH12_INTERRUPT_LAST
} LIS2DH12_interrupt_t;

/*** LIS2DH12 functions ***/

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_init(void)
 * \brief Init LIS2DH12 interface.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_init(void);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_de_init(void)
 * \brief Release LIS2DH12 interface.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_de_init(void);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_get_id(uint8_t i2c_address, uint8_t* chip_id)
 * \brief Read accelerometer chip ID.
 * \param[in]   none
 * \param[out]  chip_id: Pointer to the device chip ID.
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_get_id(uint8_t i2c_address, uint8_t* chip_id);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_set_configuration(uint8_t i2c_address, LIS2DH12_odr_t odr, uint8_t int1_threshold_dg, uint8_t int2_threshold_dg)
 * \brief Set accelerometer configuration.
 * \param[in]   odr: Data rate.
 * \param[in]   int1_threshold_dg: INT1 threshold in 0.1g (0 to 160, value 0 disables the interrupt).
 * \param[in]   int2_threshold_dg: INT2 threshold in 0.1g (0 to 160, value 0 disables the interrupt).
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_set_configuration(uint8_t i2c_address, LIS2DH12_odr_t odr, uint8_t int1_threshold_dg, uint8_t int2_threshold_dg);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_clear_interrupt(uint8_t i2c_address, LIS2DH12_interrupt_t interrupt_number, uint8_t* int_source)
 * \brief Clear interrupt.
 * \param[in]   interrupt_number: interrupt to clear.
 * \param[out]  int_source: Pointer to the INT_SRC register value.
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_clear_interrupt(uint8_t i2c_address, LIS2DH12_interrupt_t interrupt_number, uint8_t* int_source);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_get_acceleration(uint8_t i2c_address, int16_t* acceleration_x, int16_t* acceleration_y, int16_t* acceleration_z)
 * \brief Read raw accelerometer data.
 * \param[in]   none
 * \param[out]  acceleration_x: Pointer that will contain the X axis acceleration value.
 * \param[out]  acceleration_y: Pointer that will contain the Y axis acceleration value.
 * \param[out]  acceleration_z: Pointer that will contain the Z axis acceleration value.
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_get_acceleration(uint8_t i2c_address, int16_t* acceleration_x, int16_t* acceleration_y, int16_t* acceleration_z);

/*******************************************************************/
#define LIS2DH12_exit_error(base) { ERROR_check_exit(lis2dh12_status, LIS2DH12_SUCCESS, base) }

/*******************************************************************/
#define LIS2DH12_stack_error(base) { ERROR_check_stack(lis2dh12_status, LIS2DH12_SUCCESS, base) }

/*******************************************************************/
#define LIS2DH12_stack_exit_error(base, code) { ERROR_check_stack_exit(lis2dh12_status, LIS2DH12_SUCCESS, base, code) }

#endif /* __LIS2DH12_H__ */
