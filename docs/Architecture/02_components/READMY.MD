MainFirmware
    управляет жизненным циклом прошивки

NetworkServer
    работает только с сетью

CommandProcessor
    организует обработку команд

DeviceController
    управляет каналами

RelayChannel
    знает логику конкретного релейного канала

RelayHardware
    знает только физический GPIO

ConfigStorage
    знает только EEPROM и конфигурацию

StateBuilder
    собирает состояние для клиента