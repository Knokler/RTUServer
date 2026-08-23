# Матрица покрытия тестами

## ConfigStorage

| Тест | Покрывает требование | Проверяет |
|---|---|---|
| TC-CS-001 | ST-002 | две одинаковые копии EEPROM дают MemoryStatus OK |
| TC-CS-002 | ST-003 | разные копии EEPROM дают MemoryStatus FAULT |
| TC-CS-003 | ST-002 | сохранение пишет обе копии |
| TC-CS-004 | ST-004 | EEPROM не перезаписывается автоматически при ошибке |

## RelayChannel

| Тест | Покрывает требование | Проверяет |
|---|---|---|
| TC-RC-001 | FR-005 | NO + Logical ON даёт Coil ON |
| TC-RC-002 | FR-005 | NO + Logical OFF даёт Coil OFF |
| TC-RC-003 | FR-005 | NC + Logical ON даёт Coil OFF |
| TC-RC-004 | FR-005 | NC + Logical OFF даёт Coil ON |
| TC-RC-005 | FR-005 | LogicalState вычисляется из ConnectionMode и CoilState |
| TC-RC-006 | SR-005 | изменение ConnectionMode не переключает реле |

## DeviceController

| Тест | Покрывает требование | Проверяет |
|---|---|---|
| TC-DC-001 | FR-004 | поиск канала по номеру |
| TC-DC-002 | FR-004 | ошибка при неверном номере |
| TC-DC-003 | FR-005 | управление одним каналом через RelayChannel |
| TC-DC-004 | SR-004 | SET ALL OFF вызывает логическое выключение каждого канала |

## CommandParser

| Тест | Покрывает требование | Проверяет |
|---|---|---|
| TC-CP-001 | FR-003 | разбор PING |
| TC-CP-002 | FR-003 | разбор GET STATE |
| TC-CP-003 | FR-003 | разбор SET Rn ON |
| TC-CP-004 | FR-003 | разбор SET Rn OFF |
| TC-CP-005 | FR-003 | разбор SET ALL OFF |
| TC-CP-006 | FR-003 | разбор MODE Rn NC |
| TC-CP-007 | FR-003 | разбор MODE Rn NO |
| TC-CP-008 | SR-002 | отказ от TOGGLE |
| TC-CP-009 | SR-003 | отказ от SET ALL ON |
| TC-CP-010 | SR-001 | отказ от COIL-команд |
| TC-CP-011 | SR-005 | отказ от MODE ALL |
| TC-CP-012 | SR-001 | отказ от сервисных сетевых команд |

## StateBuilder

| Тест | Покрывает требование | Проверяет |
|---|---|---|
| TC-SB-001 | FR-006 | состояние содержит логические состояния каналов |
| TC-SB-002 | FR-006 | состояние содержит типы подключения |
| TC-SB-003 | FR-006 | состояние содержит состояние катушек |
| TC-SB-004 | FR-006 | состояние содержит MemoryStatus |