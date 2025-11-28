#include "ina238.h"
#include "math.h"


/*
=====================================================================
   PRIVATE FUNCTIONS
=====================================================================
*/


/*
=====================================================================
   CONSTRUCTORS
=====================================================================
*/

INA238::INA238(I2C_HandleTypeDef *I2CHandler, uint16_t deviceAddress)
    : _I2CHandler(I2CHandler), _deviceAddress(deviceAddress)
{
}


/*
=====================================================================
   METHODS
=====================================================================
*/

void INA238::reset()
{
    INA238::CONFIG.data = 0x00 | (0b1 << 15);
    INA238::write(INA238::CONFIG.address, INA238::CONFIG.data);
    HAL_Delay(100);
}

void INA238::init()
{
    INA238::CONFIG.data     = INA238::read(INA238RegisterAddress::INA238_CONFIG);
    INA238::ADC_CONFIG.data = INA238::read(INA238RegisterAddress::INA238_ADC_CONFIG);
    INA238::SHUNT_CAL.data  = INA238::read(INA238RegisterAddress::INA238_SHUNT_CAL);
    INA238::_VSHUNT.data     = INA238::read(INA238RegisterAddress::INA238_VSHUNT);
    INA238::SOVL.data       = INA238::read(INA238RegisterAddress::INA238_SOVL);
    INA238::SUVL.data       = INA238::read(INA238RegisterAddress::INA238_SUVL);
    INA238::BOVL.data       = INA238::read(INA238RegisterAddress::INA238_BOVL);
    INA238::BUVL.data       = INA238::read(INA238RegisterAddress::INA238_BUVL);
    INA238::TEMP_LIMIT.data = INA238::read(INA238RegisterAddress::INA238_TEMP_LIMIT);
    INA238::PWR_LIMIT.data  = INA238::read(INA238RegisterAddress::INA238_PWR_LIMIT);
}

void INA238::appendShuntResistance(float milliOhms, float maxMilliamps)
{
    _CURRENT_LSB = maxMilliamps / 1000.0f / (float)pow(2, 15);

    INA238::SHUNT_CAL.data = (uint16_t)(milliOhms/1000.0f * 819.2f*1000000.0f * _CURRENT_LSB);
    if ( ((INA238::CONFIG.data >> 4) & 0b1) == 1 )
        INA238::SHUNT_CAL.data =  INA238::SHUNT_CAL.data * 4;

    INA238::write(INA238::SHUNT_CAL.address, INA238::SHUNT_CAL.data);
    INA238::SHUNT_CAL.data = INA238::read(INA238::SHUNT_CAL.address);
}

void INA238::updateRegister(INA238Register *reg)
{
    if (reg->address != INA238_DEVICE_ID &&
        reg->address != INA238_MANUFACTURER_ID &&
        reg->address != INA238_POWER &&
        reg->address != INA238_CURRENT &&
        reg->address != INA238_DIETEMP &&
        reg->address != INA238_VBUS &&
        reg->address != INA238_VSHUNT)
    { INA238::write(reg->address, reg->data); }

    reg->data = INA238::read(reg->address);
}

uint16_t INA238::updateShuntVoltage()
{
    INA238::_VSHUNT.data = INA238::read(INA238RegisterAddress::INA238_VSHUNT);
    return INA238::_VSHUNT.data;
}

float INA238::getShuntVoltage()
{
    if ( ((INA238::CONFIG.data >> 4) & 0b1) == 0 )
        return 0.005f * (int16_t)(INA238::_VSHUNT.data);

    return 0.00125f * (int16_t)(INA238::_VSHUNT.data);
}

uint16_t INA238::updateBusVoltage()
{
    INA238::_VBUS.data = INA238::read(INA238RegisterAddress::INA238_VBUS);
    return INA238::_VBUS.data;
}

float INA238::getBusVoltage()
{ return 3.125f * (int16_t)(INA238::_VBUS.data); }

uint16_t INA238::updateDieTemperature()
{
    INA238::_DIETEMP.data = INA238::read(INA238RegisterAddress::INA238_DIETEMP);
    return INA238::_DIETEMP.data;
}

float INA238::getDieTemperature()
{ return (float)((INA238::_DIETEMP.data >> 4) & 0xFF) * 125.0f; }

uint16_t INA238::updateBusCurrent()
{
    _CURRENT.data = INA238::read(INA238RegisterAddress::INA238_CURRENT);
    return INA238::_CURRENT.data;
}

float INA238::getBusCurrent()
{ return _CURRENT_LSB * (int16_t)(INA238::_CURRENT.data) * 1000.0f; }

uint32_t INA238::updatePower()
{
    _POWER = INA238::readWord(INA238RegisterAddress::INA238_POWER);
    return INA238::_POWER;
}

float INA238::getPower()
{ return 0.2f * _CURRENT_LSB * _POWER; }


uint16_t INA238::updateDiagnosticFlags()
{
    INA238::DIAG_ALRT.data = INA238::read(INA238RegisterAddress::INA238_DIAG_ALRT);
    return INA238::DIAG_ALRT.data;
}


void INA238::setRegisterPointer(uint8_t registerAddress)
{
    HAL_I2C_Master_Transmit(
            _I2CHandler, (_deviceAddress << 0b1),
            &registerAddress, 1, HAL_MAX_DELAY);
}

void INA238::write(uint8_t registerAddress, uint16_t payload)
{
    _payloadBuffer[0] = registerAddress;
    _payloadBuffer[1] = (payload >> 8) & 0xFF;
    _payloadBuffer[2] = (payload >> 0) & 0xFF;

    HAL_I2C_Master_Transmit(
            _I2CHandler, (_deviceAddress << 0b1),
            _payloadBuffer, 3, HAL_MAX_DELAY);
}

uint16_t INA238::read(uint8_t registerAddress)
{
    HAL_I2C_Master_Transmit(
            _I2CHandler, (_deviceAddress << 0b1),
            &registerAddress, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(
            _I2CHandler, (_deviceAddress << 0b1),
            _payloadBuffer, 2, HAL_MAX_DELAY);
    return (((uint16_t)_payloadBuffer[0] << 8) | _payloadBuffer[1]);
}

uint32_t INA238::readWord(uint8_t registerAddress)
{
    HAL_I2C_Master_Transmit(
            _I2CHandler, (_deviceAddress << 0b1),
            &registerAddress, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(
            _I2CHandler, (_deviceAddress << 0b1),
            _payloadBuffer, 3, HAL_MAX_DELAY);
    return (((uint32_t)_payloadBuffer[0] << 16) |
            ((uint32_t)_payloadBuffer[1] << 8) |
            ((uint32_t)_payloadBuffer[2] << 0));
}
