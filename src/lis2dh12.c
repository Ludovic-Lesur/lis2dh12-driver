/*
 * lis2dh12.c
 *
 *  Created on: 08 may. 2026
 *      Author: Ludo
 */

#include "lis2dh12.h"

#ifndef LIS2DH12_DRIVER_DISABLE_FLAGS_FILE
#include "lis2dh12_driver_flags.h"
#endif
#include "lis2dh12_hw.h"
#include "types.h"

/*** LIS2DH12 local macros ***/

#define LIS2DH12_WRITE_COMMAND_BUFFER_SIZE  2

/*** LIS2DH12 local structures ***/

/*******************************************************************/
typedef enum {
    LIS2DH12_REGISTER_STATUS_REG_AUX = 0x07,
    LIS2DH12_REGISTER_OUT_TEMP_L = 0x0C,
    LIS2DH12_REGISTER_OUT_TEMP_H = 0x0D,
    LIS2DH12_REGISTER_WHO_AM_I = 0x0F,
    LIS2DH12_REGISTER_CTRL_REG0 = 0x1E,
    LIS2DH12_REGISTER_TEMP_CFG_REG = 0x1F,
    LIS2DH12_REGISTER_CTRL_REG1 = 0x20,
    LIS2DH12_REGISTER_CTRL_REG2 = 0x21,
    LIS2DH12_REGISTER_CTRL_REG3 = 0x22,
    LIS2DH12_REGISTER_CTRL_REG4 = 0x23,
    LIS2DH12_REGISTER_CTRL_REG5 = 0x24,
    LIS2DH12_REGISTER_CTRL_REG6 = 0x25,
    LIS2DH12_REGISTER_REFERENCE = 0x26,
    LIS2DH12_REGISTER_STATUS_REG = 0x27,
    LIS2DH12_REGISTER_OUT_X_L = 0x28,
    LIS2DH12_REGISTER_OUT_X_H = 0x29,
    LIS2DH12_REGISTER_OUT_Y_L = 0x2A,
    LIS2DH12_REGISTER_OUT_Y_H = 0x2B,
    LIS2DH12_REGISTER_OUT_Z_L = 0x2C,
    LIS2DH12_REGISTER_OUT_Z_H = 0x2D,
    LIS2DH12_REGISTER_FIFO_CTRL_REG = 0x2E,
    LIS2DH12_REGISTER_FIFO_SRC_REG = 0x2F,
    LIS2DH12_REGISTER_INT1_CFG = 0x30,
    LIS2DH12_REGISTER_INT1_SRC = 0x31,
    LIS2DH12_REGISTER_INT1_THS = 0x32,
    LIS2DH12_REGISTER_INT1_DURATION = 0x33,
    LIS2DH12_REGISTER_INT2_CFG = 0x34,
    LIS2DH12_REGISTER_INT2_SRC = 0x35,
    LIS2DH12_REGISTER_INT2_THS = 0x36,
    LIS2DH12_REGISTER_INT2_DURATION = 0x37,
    LIS2DH12_REGISTER_CLICK_CFG = 0x38,
    LIS2DH12_REGISTER_CLICK_SRC = 0x39,
    LIS2DH12_REGISTER_CLOCK_THS = 0x3A,
    LIS2DH12_REGISTER_TIME_LIMIT = 0x3B,
    LIS2DH12_REGISTER_TIME_LATENCY = 0x3C,
    LIS2DH12_REGISTER_TIME_WINDOW = 0x3D,
    LIS2DH12_REGISTER_ACT_THS = 0x3E,
    LIS2DH12_REGISTER_ACT_DUR = 0x3F,
    LIS2DH12_REGISTER_LAST
} LIS2DH12_register_t;

/*******************************************************************/
typedef enum {
    LIS2DH12_FULL_SCALE_DG_2G = 20,
    LIS2DH12_FULL_SCALE_DG_4G = 40,
    LIS2DH12_FULL_SCALE_DG_8G = 80,
    LIS2DH12_FULL_SCALE_DG_16G = 160,
    LIS2DH12_FULL_SCALE_DG_LAST
} LIS2DH12_full_scale_dg_t;

/*******************************************************************/
typedef enum {
    LIS2DH12_FULL_SCALE_2G = 0b00,
    LIS2DH12_FULL_SCALE_4G = 0b01,
    LIS2DH12_FULL_SCALE_8G = 0b10,
    LIS2DH12_FULL_SCALE_16G = 0b11,
    LIS2DH12_FULL_SCALE_LAST
} LIS2DH12_full_scale_t;

/*** LIS2DH12 local global variables ***/

static const uint8_t LIS2DH12_THRESHOLD_RATIO[LIS2DH12_FULL_SCALE_LAST] = { 16, 32, 62, 186 };

/*** LIS2DH12 local functions ***/

/*******************************************************************/
static LIS2DH12_status_t _LIS2DH12_write_register(uint8_t i2c_address, LIS2DH12_register_t register_address, uint8_t value) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    uint8_t register_write_command[LIS2DH12_WRITE_COMMAND_BUFFER_SIZE] = { register_address, value };
    // Check parameters.
    if (register_address >= LIS2DH12_REGISTER_LAST) {
        status = LIS2DH12_ERROR_REGISTER_ADDRESS;
        goto errors;
    }
    // I2C transfer.
    status = LIS2DH12_HW_i2c_write(i2c_address, register_write_command, LIS2DH12_WRITE_COMMAND_BUFFER_SIZE, 1);
    if (status != LIS2DH12_SUCCESS) goto errors;
errors:
   return status;
}

/*******************************************************************/
static LIS2DH12_status_t _LIS2DH12_read_register(uint8_t i2c_address, LIS2DH12_register_t register_address, uint8_t *value) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    uint8_t local_addr = register_address;
    // Check parameters.
    if (register_address >= LIS2DH12_REGISTER_LAST) {
        status = LIS2DH12_ERROR_REGISTER_ADDRESS;
        goto errors;
    }
    if (value == NULL) {
        status = LIS2DH12_ERROR_NULL_PARAMETER;
        goto errors;
    }
    // I2C transfer.
    status = LIS2DH12_HW_i2c_write(i2c_address, &local_addr, 1, 1);
    if (status != LIS2DH12_SUCCESS) goto errors;
    status = LIS2DH12_HW_i2c_read(i2c_address, value, 1);
    if (status != LIS2DH12_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
static uint8_t _LIS2DH12_compute_ths_register(LIS2DH12_full_scale_t full_scale, uint8_t threshold_dg) {
    // Local variables.
    uint32_t tmp_u32 = (((uint32_t) threshold_dg) * 100);
    uint8_t ths = (uint8_t) ((tmp_u32) / ((uint32_t) (LIS2DH12_THRESHOLD_RATIO[full_scale])));
    // Compute threshold register.
    return ths;
}

/*** LIS2DH12 functions ***/

/*******************************************************************/
LIS2DH12_status_t LIS2DH12_init(void) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    // Init hardware interface.
    status = LIS2DH12_HW_init();
    if (status != LIS2DH12_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
LIS2DH12_status_t LIS2DH12_de_init(void) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    // Init hardware interface.
    status = LIS2DH12_HW_de_init();
    if (status != LIS2DH12_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
LIS2DH12_status_t LIS2DH12_get_id(uint8_t i2c_address, uint8_t* chip_id) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    // Read chip ID.
    status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_WHO_AM_I, chip_id);
    return status;
}

/*******************************************************************/
LIS2DH12_status_t LIS2DH12_set_configuration(uint8_t i2c_address, LIS2DH12_odr_t odr, uint8_t int1_threshold_dg, uint8_t int2_threshold_dg) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    LIS2DH12_full_scale_t full_scale = 0;
    uint8_t unused = 0;
    // Check state.
    if ((int1_threshold_dg == 0) && (int2_threshold_dg == 0)) {
        // Enter power-down mode.
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG1, 0x00);
        if (status != LIS2DH12_SUCCESS) goto errors;
    }
    else {
        // Compute full scale dynamically.
        if ((int1_threshold_dg >= LIS2DH12_FULL_SCALE_DG_16G) || (int2_threshold_dg >= LIS2DH12_FULL_SCALE_DG_16G)) {
            status = LIS2DH12_ERROR_INTERRUPT_THRESHOLD;
            goto errors;
        }
        else if ((int1_threshold_dg >= LIS2DH12_FULL_SCALE_DG_8G) || (int2_threshold_dg >= LIS2DH12_FULL_SCALE_DG_8G)) {
            full_scale = LIS2DH12_FULL_SCALE_16G;
        }
        else if ((int1_threshold_dg >= LIS2DH12_FULL_SCALE_DG_4G) || (int2_threshold_dg >= LIS2DH12_FULL_SCALE_DG_4G)) {
            full_scale = LIS2DH12_FULL_SCALE_8G;
        }
        else if ((int1_threshold_dg >= LIS2DH12_FULL_SCALE_DG_2G) || (int2_threshold_dg >= LIS2DH12_FULL_SCALE_DG_2G)) {
            full_scale = LIS2DH12_FULL_SCALE_4G;
        }
        else {
            full_scale = LIS2DH12_FULL_SCALE_2G;
        }
        // Configure full scale.
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG4, ((full_scale << 4) & 0x30));
        if (status != LIS2DH12_SUCCESS) goto errors;
        // Configure ODR.
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG1, ((odr << 4) | 0x0F));
        if (status != LIS2DH12_SUCCESS) goto errors;
        // Latch interrupts.
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG5, 0x0A);
        if (status != LIS2DH12_SUCCESS) goto errors;
    }
    // Configure INT1.
    if (int1_threshold_dg == 0) {
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG3, 0x00);
        if (status != LIS2DH12_SUCCESS) goto errors;
    }
    else {
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG3, 0x40);
        if (status != LIS2DH12_SUCCESS) goto errors;
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_INT1_CFG, 0x2A);
        if (status != LIS2DH12_SUCCESS) goto errors;
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_INT1_THS, _LIS2DH12_compute_ths_register(full_scale, int1_threshold_dg));
        if (status != LIS2DH12_SUCCESS) goto errors;
    }
    status = LIS2DH12_clear_interrupt(i2c_address, LIS2DH12_INTERRUPT_INT1, &unused);
    if (status != LIS2DH12_SUCCESS) goto errors;
    // Configure INT2.
    if (int2_threshold_dg == 0) {
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG6, 0x00);
        if (status != LIS2DH12_SUCCESS) goto errors;
    }
    else {
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_CTRL_REG6, 0x22);
        if (status != LIS2DH12_SUCCESS) goto errors;
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_INT2_CFG, 0x2A);
        if (status != LIS2DH12_SUCCESS) goto errors;
        status = _LIS2DH12_write_register(i2c_address, LIS2DH12_REGISTER_INT2_THS, _LIS2DH12_compute_ths_register(full_scale, int2_threshold_dg));
        if (status != LIS2DH12_SUCCESS) goto errors;
    }
    status = LIS2DH12_clear_interrupt(i2c_address, LIS2DH12_INTERRUPT_INT2, &unused);
    if (status != LIS2DH12_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
LIS2DH12_status_t LIS2DH12_clear_interrupt(uint8_t i2c_address, LIS2DH12_interrupt_t interrupt_number, uint8_t* int_source) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    // Check interrupt.
    switch (interrupt_number) {
    case LIS2DH12_INTERRUPT_INT1:
        status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_INT1_SRC, int_source);
        break;
    case LIS2DH12_INTERRUPT_INT2:
        status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_INT2_SRC, int_source);
        break;
    default:
        status = LIS2DH12_ERROR_INTERRUPT;
        break;
    }
    return status;
}

/*******************************************************************/
LIS2DH12_status_t LIS2DH12_get_acceleration(uint8_t i2c_address, int16_t* acceleration_x, int16_t* acceleration_y, int16_t* acceleration_z) {
    // Local variables.
    LIS2DH12_status_t status = LIS2DH12_SUCCESS;
    uint8_t data_h = 0;
    uint8_t data_l = 0;
    // Read X axis acceleration data.
    status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_OUT_X_H, &data_h);
    if (status != LIS2DH12_SUCCESS) goto errors;
    status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_OUT_X_L, &data_l);
    if (status != LIS2DH12_SUCCESS) goto errors;
    (*acceleration_x) = (data_h << 8) | data_l;
    // Read Y axis acceleration data.
    status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_OUT_Y_H, &data_h);
    if (status != LIS2DH12_SUCCESS) goto errors;
    status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_OUT_Y_L, &data_l);
    if (status != LIS2DH12_SUCCESS) goto errors;
    (*acceleration_y) = (data_h << 8) | data_l;
    // Read Z axis acceleration data.
    status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_OUT_Z_H, &data_h);
    if (status != LIS2DH12_SUCCESS) goto errors;
    status = _LIS2DH12_read_register(i2c_address, LIS2DH12_REGISTER_OUT_Z_L, &data_l);
    if (status != LIS2DH12_SUCCESS) goto errors;
    (*acceleration_z) = (data_h << 8) | data_l;
errors:
    return status;
}
