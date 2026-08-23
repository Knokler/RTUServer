# Порядок создания модулей

Порядок создания модулей должен совпадать с порядком TDD.

Главный порядок:

1. ConfigStorage
2. RelayChannel
3. DeviceController
4. CommandParser
5. CommandProcessor
6. StateBuilder
7. NetworkServer
8. Интеграция прошивки

---

# Этап 1 — ConfigStorage

## Тестовая папка

```text
test/test_config_storage
```

## Создаваемые файлы

```text
lib/CoreTypes/CoreTypes.h
lib/ConfigStorage/ConfigStorage.h
lib/ConfigStorage/ConfigStorage.cpp
```

## Что проверяется

- чтение двух одинаковых копий маски
- обнаружение разных копий маски
- `MemoryStatus = OK`
- `MemoryStatus = FAULT`
- использование безопасной маски при ошибке
- запись двух копий при сохранении
- EEPROM не перезаписывается автоматически при ошибке

## Примечание

`CoreTypes` создаётся здесь только как минимальная зависимость для `ConfigStorage`.

На этом этапе не создаются:

- RelayChannel
- RelayHardware
- DeviceController
- CommandParser
- CommandProcessor
- StateBuilder
- NetworkServer

---

# Этап 2 — RelayChannel

## Тестовая папка

```text
test/test_relay_channel
```

## Создаваемые файлы

```text
lib/RelayChannel/RelayChannel.h
lib/RelayChannel/RelayChannel.cpp
```

## Что проверяется

- `NO + Logical ON -> Coil ON`
- `NO + Logical OFF -> Coil OFF`
- `NC + Logical ON -> Coil OFF`
- `NC + Logical OFF -> Coil ON`
- `LogicalState` вычисляется из `ConnectionMode` и `CoilState`
- изменение `ConnectionMode` не переключает катушку

## Примечание

На этом этапе настоящий GPIO не создаётся.

Для тестов используется fake-аппаратный слой.

`RelayChannel` не должен читать EEPROM напрямую.

`RelayChannel` не должен хранить отдельный постоянный `LogicalState`.

---

# Этап 3 — DeviceController

## Тестовая папка

```text
test/test_device_controller
```

## Создаваемые файлы

```text
lib/DeviceController/DeviceController.h
lib/DeviceController/DeviceController.cpp
```

## Что проверяется

- инициализация каналов
- поиск канала по номеру
- ошибка при неверном номере канала
- управление одним каналом
- `SET ALL OFF` как логическое выключение всех каналов
- отсутствие прямой записи общего `coilMask`

## Примечание

`DeviceController` работает через `RelayChannel`.

`DeviceController` не разбирает текстовые команды.

`DeviceController` не работает с TCP.

`DeviceController` не должен напрямую писать GPIO.

---

# Этап 4 — CommandParser

## Тестовая папка

```text
test/test_command_parser
```

## Создаваемые файлы

```text
lib/CommandParser/CommandParser.h
lib/CommandParser/CommandParser.cpp
```

## Что проверяется

Разбор разрешённых команд:

```text
PING
GET STATE
SET Rn ON
SET Rn OFF
SET ALL OFF
MODE Rn NC
MODE Rn NO
```

Отказ от запрещённых команд:

```text
TOGGLE Rn
TOGGLE ALL
SET ALL ON
MODE ALL NC
MODE ALL NO
COIL Rn ON
COIL Rn OFF
COIL ALL ON
COIL ALL OFF
EEPROM RESET
TEST WDT
REBOOT
```

Также проверяется отказ от:

- пустой команды
- неизвестной команды
- неполной команды
- неверного номера канала
- неверного состояния
- неверного типа подключения

## Примечание

`CommandParser` только разбирает текст.

Он не управляет каналами, EEPROM, GPIO и TCP.

---

# Этап 5 — CommandProcessor

## Тестовая папка

```text
test/test_command_processor
```

## Создаваемые файлы

```text
lib/CommandProcessor/CommandProcessor.h
lib/CommandProcessor/CommandProcessor.cpp

lib/CommandHandlers/SystemCommandHandler.h
lib/CommandHandlers/SystemCommandHandler.cpp

lib/CommandHandlers/ChannelCommandHandler.h
lib/CommandHandlers/ChannelCommandHandler.cpp

lib/CommandHandlers/SafetyCommandHandler.h
lib/CommandHandlers/SafetyCommandHandler.cpp

lib/CommandHandlers/ConfigCommandHandler.h
lib/CommandHandlers/ConfigCommandHandler.cpp

lib/CommandHandlers/StateCommandHandler.h
lib/CommandHandlers/StateCommandHandler.cpp
```

## Что проверяется

- `PING` обрабатывается как системная команда
- `SET Rn ON` передаётся в `DeviceController`
- `SET Rn OFF` передаётся в `DeviceController`
- `SET ALL OFF` передаётся в `DeviceController`
- `MODE Rn NC` передаётся в `DeviceController`
- `MODE Rn NO` передаётся в `DeviceController`
- `GET STATE` передаётся в `StateBuilder`
- ошибка парсинга возвращает ошибочный ответ
- запрещённая команда возвращает ошибочный ответ
- неизвестная команда возвращает ошибочный ответ

## Примечание

`CommandProcessor` не обращается к GPIO.

`CommandProcessor` не обращается к `RelayHardware`.

`CommandProcessor` не пишет EEPROM напрямую.

---

# Этап 6 — StateBuilder

## Тестовая папка

```text
test/test_state_builder
```

## Создаваемые файлы

```text
lib/StateBuilder/StateBuilder.h
lib/StateBuilder/StateBuilder.cpp
```

## Что проверяется

- состояние содержит логические состояния каналов
- состояние содержит тип подключения `NC/NO`
- состояние содержит состояние катушки
- состояние содержит `MemoryStatus`
- текст ответа помещается в буфер

## Примечание

`StateBuilder` только собирает состояние.

Он не переключает реле.

Он не пишет EEPROM.

Он не разбирает команды.

Он не работает с TCP.

---

# Этап 7 — NetworkServer

## Тестовая папка

```text
test/test_network_server
```

## Создаваемые файлы

```text
lib/NetworkServer/NetworkServer.h
lib/NetworkServer/NetworkServer.cpp
```

## Что проверяется

- получение IP через DHCP
- отсутствие статического fallback-IP
- приём строки команды
- передача строки в `CommandProcessor`
- отправка ответа клиенту
- закрытие соединения после ответа
- корректная обработка отсутствия клиента

## Примечание

`NetworkServer` не знает смысл команд.

`NetworkServer` не управляет реле.

`NetworkServer` не пишет EEPROM.

---

# Этап 8 — Интеграция прошивки

## Создаваемые файлы

```text
src/main.cpp

lib/RelayHardware/RelayHardware.h
lib/RelayHardware/RelayHardware.cpp
```

## Что проверяется

Полный путь:

```text
NetworkServer
-> CommandProcessor
-> CommandHandler
-> DeviceController
-> RelayChannel
-> RelayHardware
-> GPIO
```

## Минимальная прошивка должна поддерживать

```text
PING
GET STATE
SET Rn ON
SET Rn OFF
SET ALL OFF
MODE Rn NC
MODE Rn NO
```

## Примечание

Реальный `RelayHardware` создаётся на этапе интеграции, когда логика `RelayChannel` уже проверена тестами.

`main.cpp` не содержит бизнес-логику.

`main.cpp` только связывает готовые модули.