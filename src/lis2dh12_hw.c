/*
 * lis2dh12_hw.c
 *
 *  Created on: 08 may. 2026
 *      Author: Ludo
 */

#include "lis2dh12_hw.h"

#ifndef LIS2DH12_DRIVER_DISABLE_FLAGS_FILE
#include "lis2dh12_driver_flags.h"
#endif
#include "lis2dh12.h"
#include "types.h"

#ifndef LIS2DH12_DRIVER_DISABLE

/*** LIS2DH12 HW functions ***/

/*******************************************************************/
LIS2DH12_status_t __attribute__((weak)) LIS2DH12_HW_init(void) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    return status;
}

/*******************************************************************/
LIS2DH12_status_t __attribute__((weak)) LIS2DH12_HW_de_init(void) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    return status;
}

/*******************************************************************/
LIS2DH12_status_t __attribute__((weak)) LIS2DH12_HW_i2c_write(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes, uint8_t stop_flag) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    UNUSED(i2c_address);
    UNUSED(data);
    UNUSED(data_size_bytes);
    UNUSED(stop_flag);
    return status;
}

/*******************************************************************/
LIS2DH12_status_t __attribute__((weak)) LIS2DH12_HW_i2c_read(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    UNUSED(i2c_address);
    UNUSED(data);
    UNUSED(data_size_bytes);
    return status;
}

#endif /* LIS2DH12_DRIVER_DISABLE */
