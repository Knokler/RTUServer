# План тестирования NetPowerRTU

В этой папке описывается порядок TDD и группы unit test.

Цель:

- сначала проверить независимую бизнес-логику
- потом проверить обработку команд
- потом проверить сбор состояния
- только после этого переходить к железу и сети

## Порядок тестирования

1. ConfigStorage
2. RelayChannel
3. DeviceController
4. CommandParser
5. CommandProcessor
6. StateBuilder
7. NetworkServer
8. Интеграционный тест прошивки

## Важное правило

Unit test не должен зависеть от настоящего Ethernet, EEPROM и GPIO.

Для тестов используются fake-объекты:

- FakeEeprom
- FakeRelayHardware
- FakeChannel
- FakeNetworkTransport