/*
 * lis2dh12_hw.h
 *
 *  Created on: 08 may. 2026
 *      Author: Ludo
 */

#ifndef __LIS2DH12_HW_H__
#define __LIS2DH12_HW_H__

#ifndef LIS2DH12_DRIVER_DISABLE_FLAGS_FILE
#include "lis2dh12_driver_flags.h"
#endif
#include "lis2dh12.h"
#include "types.h"

#ifndef LIS2DH12_DRIVER_DISABLE

/*** LIS2DH12 HW functions ***/

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_HW_init(void)
 * \brief Init LIS2DH12 hardware interface.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_HW_init(void);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_HW_de_init(void)
 * \brief Release LIS2DH12 hardware interface.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_HW_de_init(void);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_HW_i2c_write(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes, uint8_t stop_flag)
 * \brief Write data to sensor over I2C bus.
 * \param[in]   i2c_address: 7-bits sensor address.
 * \param[in]   data: Byte array to send.
 * \param[in]   data_size_bytes: Number of bytes to send.
 * \param[in]   stop_flag: Generate stop condition at the end of the transfer if non zero.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_HW_i2c_write(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes, uint8_t stop_flag);

/*!******************************************************************
 * \fn LIS2DH12_status_t LIS2DH12_HW_i2c_read(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes)
 * \brief Read data from sensor over I2C bus.
 * \param[in]   i2c_address: 7-bits sensor address.
 * \param[in]   data_size_bytes: Number of bytes to read.
 * \param[out]  data: Byte array that will contain the read data.
 * \retval      Function execution status.
 *******************************************************************/
LIS2DH12_status_t LIS2DH12_HW_i2c_read(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes);

#endif /* LIS2DH12_DRIVER_DISABLE */

#endif /* __LIS2DH12_HW_H__ */
