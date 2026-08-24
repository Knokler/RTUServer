# TDD status

## 1. ConfigStorage

- [x] CoreTypes.h
- [x] IEepromDriver
- [x] ConfigStorage.load()
- [x] load(): EEPROM copy A == copy B -> MemoryStatus::Ok
- [x] load(): EEPROM copy A != copy B -> MemoryStatus::Fault
- [x] load(): EEPROM mismatch -> safe mask 0x0F
- [x] ConfigStorage.save()
- [x] save(): пишет connectionMask в EEPROM copy A
- [x] save(): пишет connectionMask в EEPROM copy B
- [x] ArduinoEepromDriver
- [x] Doxygen comments

## 2. RelayChannel

- [x] RelayChannel.h создан
- [x] RelayChannel.cpp создан
- [x] test_relay_channel создан
- [x] RED: NC + coil OFF -> load ON
- [x] forced GREEN: NC + coil OFF -> load ON

Next:
- [x] заменить forced GREEN на минимальную рабочую реализацию isLoadOn()
- [x] RED: NC + coil ON -> load OFF
- [x] RED: NO + coil OFF -> load OFF
- [x] RED: NO + coil ON -> load ON
- [x] добавить getCoilForLoad()

## 3. DeviceController

- [x] DeviceController.h
- [x] DeviceController.cpp
- [x] IRelayHardware
- [x] RED: NC + load ON -> coil OFF
- [x] forced GREEN
- [x] minimal implementation
- [x] test: connectionMask bits work for 8 channels
- [x] 8 tests PASSED

## Power_Switch / NetPowerRTU — текущий статус

## CommandParser

- [x] PING
- [x] Unknow
- [x] SET R1 ON
- [x] SET R1..R8 ON
- [x] SET R1..R8 OFF
- [x] SET ALL OFF
- [x] MODE R1 NC
- [x] MODE R1..R8 NC
- [x] GREEN после исправления MODE
- [x] MODE R1..R8 NC
- [x] MODE R1..R8 NO

- [x] GREEN

### Текущий рабочий смысл парсера

```text
PING
SET R1 ON
SET R1 OFF
...
SET R8 ON
SET R8 OFF

## CommandProcessor

## CommandProcessor

- [x] переписан на switch/case
- [x] Ping -> "PONG"
- [x] GetState -> "STATE"
- [x] Unknow -> "ERR"
- [x] SetLoadState вызывает _device->setLoadState(...)
- [x] SetLoadState возвращает "OK", если OperationStatus::Ok
- [x] test_command_proccesor PASSED