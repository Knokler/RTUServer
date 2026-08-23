# Тесты команд

## Разрешённые команды

Должны успешно разбираться:

- PING
- GET STATE
- SET Rn ON
- SET Rn OFF
- SET ALL OFF
- MODE Rn NC
- MODE Rn NO

---

## Запрещённые команды

Должны отклоняться:

- TOGGLE Rn
- TOGGLE ALL
- SET ALL ON
- MODE ALL NC
- MODE ALL NO
- COIL Rn ON
- COIL Rn OFF
- EEPROM RESET
- TEST WDT
- REBOOT

---

## Ошибки формата

Должны отклоняться:

- пустая команда
- неизвестная команда
- неполная команда
- неверный номер канала
- неверное состояние
- неверный тип подключения