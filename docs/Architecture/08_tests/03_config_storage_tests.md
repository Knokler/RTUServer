# Тесты ConfigStorage

## TC-CS-001 — Загрузка исправной конфигурации

Дано:

- EEPROM copy A = 0x0F
- EEPROM copy B = 0x0F

Ожидается:

- connectionMask = 0x0F
- MemoryStatus = OK

---

## TC-CS-002 — Обнаружение ошибки памяти

Дано:

- EEPROM copy A = 0x0F
- EEPROM copy B = 0x0E

Ожидается:

- connectionMask = SafeConnectionMask
- MemoryStatus = FAULT

---

## TC-CS-003 — Сохранение конфигурации

Дано:

- новая маска = 0x0B

Ожидается:

- EEPROM copy A = 0x0B
- EEPROM copy B = 0x0B

---

## TC-CS-004 — EEPROM не лечится автоматически

Дано:

- EEPROM copy A != EEPROM copy B

Ожидается:

- MemoryStatus = FAULT
- прошивка использует безопасную маску
- повреждённые EEPROM-данные не перезаписываются автоматически