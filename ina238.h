#ifndef _INA238_H_
#define _INA238_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


// ____ INA238 BUS VOLTAGE AND CURRENT MONITOR ____________________________________________________
/*
    Datasheet: https://www.ti.com/lit/ds/symlink/ina238.pdf#page=24&zoom=100,0,513
*/

#include "main.h"

typedef enum : uint8_t
{
    INA238_CONFIG           = 0x00,
    INA238_ADC_CONFIG       = 0x01,
    INA238_SHUNT_CAL        = 0x02,
    INA238_VSHUNT           = 0x04,
    INA238_VBUS             = 0x05,
    INA238_DIETEMP          = 0x06,
    INA238_CURRENT          = 0x07,
    INA238_POWER            = 0x08,
    INA238_DIAG_ALRT        = 0x0B,
    INA238_SOVL             = 0x0C,
    INA238_SUVL             = 0x0D,
    INA238_BOVL             = 0x0E,
    INA238_BUVL             = 0x0F,
    INA238_TEMP_LIMIT       = 0x10,
    INA238_PWR_LIMIT        = 0x11,
    INA238_MANUFACTURER_ID  = 0x3E,
    INA238_DEVICE_ID        = 0x3F,
} INA238RegisterAddress;

typedef struct
{
    INA238RegisterAddress address;
    uint16_t data;
} INA238Register;

class INA238
{
public:
    INA238(I2C_HandleTypeDef *I2CHandler, uint16_t deviceAddress);

public:
    INA238Register CONFIG       = {INA238_CONFIG, 0x0000};
    INA238Register ADC_CONFIG   = {INA238_ADC_CONFIG, 0x0000};
    INA238Register SHUNT_CAL    = {INA238_SHUNT_CAL, 0x000};
    INA238Register DIAG_ALRT    = {INA238_DIAG_ALRT, 0x0000};
    INA238Register SOVL         = {INA238_SOVL, 0x0000};
    INA238Register SUVL         = {INA238_SUVL, 0x0000};
    INA238Register BOVL         = {INA238_BOVL, 0x0000};
    INA238Register BUVL         = {INA238_BUVL, 0x0000};
    INA238Register TEMP_LIMIT   = {INA238_TEMP_LIMIT, 0x0000};
    INA238Register PWR_LIMIT    = {INA238_PWR_LIMIT, 0x0000};

private:
    I2C_HandleTypeDef *_I2CHandler;
    uint16_t _deviceAddress;
    uint8_t _payloadBuffer[3];
    float _CURRENT_LSB;

    INA238Register _VSHUNT       = {INA238_VSHUNT, 0x0000};
    INA238Register _VBUS         = {INA238_VBUS, 0x0000};
    INA238Register _DIETEMP      = {INA238_DIETEMP, 0x0000};
    INA238Register _CURRENT      = {INA238_CURRENT, 0x0000};
    uint32_t _POWER;

public:
    void reset();
    void init();
    void appendShuntResistance(float milliOhms, float maxMilliamps);

    void updateRegister(INA238Register *reg);

    uint16_t updateShuntVoltage();
    float getShuntVoltage();
    uint16_t updateBusVoltage();
    float getBusVoltage();
    uint16_t updateDieTemperature();
    float getDieTemperature();
    uint16_t updateBusCurrent();
    float getBusCurrent();
    uint32_t updatePower();
    float getPower();
    uint16_t updateDiagnosticFlags();

private:
    void setRegisterPointer(uint8_t registerAddress);
    void write(uint8_t registerAddress, uint16_t payload);
    uint16_t read(uint8_t registerAddress);
    uint32_t readWord(uint8_t registerAddress);
};

// ____ INA238 BUS VOLTAGE AND CURRENT MONITOR ____________________________________________________


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _INA238_H_ */
