# TDD status

## 2026-10-01 — MQTT в прошивке

- RED: тест транспорта добавлен до реализации; запуск не собирался из-за отсутствующего MqttTransport.cpp.
- GREEN: `tools/verify_mqtt.ps1` — 39 проверок, 0 ошибок, настоящие parser/processor/controller
  с fake MQTT/Ethernet в AVR-симуляторе. Исправлена загрузка .data симулятора;
  скрипт требует явный успешный итог, а не только exit code GDB.
- Собраны Uno W5100/W5500 MQTT, Nano W5500 MQTT, Mega W5100 MQTT; также прежние
  Uno W5100 TCP и Nano ENC28J60. Память TCP-only профилей не изменилась.
- По разрешению пользователя загружена Uno W5100 MQTT на COM6, avrdude verify успешен.
- На устройстве DHCP/READY успешны, TCP GET STATE возвращает полный STATE.
- После добавления пользователем узкого входящего правила Windows Firewall получено
  MQTT CONNECTED. `tools/test_mqtt_live.py --serial-port COM6` завершился PASS:
  ответы GET STATE, PING, GET CONFIG совпали через TCP и MQTT; online и retained
  state получены. До добавления правила была ошибка MQTT CONNECT FAILED -2.
- Переключение физических реле, Last Will и reconnect с реальным брокером ещё не проверены.

## 2026-10-01 — восстановление active HIGH (актуальная настройка)

- Пользователь уточнил, что инверсия состояния нагрузки объяснялась режимом NC,
  и попросил вернуть HIGH. Для Uno/Mega восстановлен `RelayActiveLow = false`.
- Nano остаётся active LOW. Обновлены static_assert и документация; NC/NO и EEPROM
  не изменены. Предыдущая запись о возврате LOW отменена этим уточнением.
- Повторная сборка и загрузка в этом изменении не выполнялись.

## 2026-10-01 — возврат active LOW по уточнению пользователя

- Для общего релейного профиля Uno/Mega возвращён `RelayActiveLow = true`;
  Nano уже использовал LOW. NC/NO и EEPROM не менялись.
- Существующая проверка static_assert обновлена на LOW.
- После правки сборки и тесты не выполнены: запрос запуска PlatformIO отклонён
  пользователем. Загрузка и аппаратная проверка исправленной полярности ожидаются.
- Пользователь подтвердил работу сети на Uno с релейным шилдом и работу клиента
  после исправления IP; физическое управление до этой правки было инвертировано.

## 2026-10-01 — сравнительная проверка на Mega 2560

- Добавлен `mega_w5100`, наследующий релейные и сетевые настройки `uno_w5100`.
- Обычная прошивка успешно собрана: Flash 21982/253952, RAM 962/8192.
- Пользователь загрузил прошивку на Mega: с Ethernet и релейным шилдом,
  без дополнительного питания, подтверждены FOUND, DHCP OK (192.168.120.104),
  запуск TCP-сервера на 5020 и READY. Лог предоставлен пользователем.
- TCP-команды, физическое переключение реле и запуск Unity на Mega ещё не подтверждены.
- Пользователь подтвердил DHCP на Uno W5100 без релейного шилда; с ним сбой сохраняется.
- Уточнение к записи ниже: HIGH был выбран по неоднозначной проверке ON/OFF
  при конфигурации NC; фактическая полярность шилда пока не подтверждена.

## 2026-10-01 — полярность релейного шилда Uno

- По подтверждению пользователя Uno Relay4 исправлен на active HIGH; Nano остаётся active LOW.
- Обновлены существующие static_assert для полярности обоих профилей.
- Прошивки `uno_w5500` и `nano_w5500` успешно собраны: Flash 21002/32256
  и 20996/30720 соответственно, RAM по 926/2048.
- `test_board_profile` скомпилирован для обоих профилей без загрузки и выполнения
  (`SKIPPED`); проверки static_assert прошли при компиляции.
- Аппаратная проверка исправления и совместной работы Ethernet/реле ещё не выполнена.

## 2026-10-01 — уточнение Ethernet-чипа, Uno W5500

- [x] По сообщению пользователя `nano_w5500` работает на Uno без релейного шилда.
- [x] Добавлен `uno_w5500`: W5500 + Uno Relay4, восемь логических каналов.
- [x] Обычная прошивка собирается: Flash 21004/32256, RAM 926/2048.
- [ ] Выполнить тесты на подключённой Uno именно через `pio test -e uno_w5500`.
- [ ] Проверить DHCP/TCP и четыре физических реле в совместной сборке шилдов.

Добавление этого профиля не сопровождалось загрузкой прошивки или запуском
тестов на устройстве. Ниже сохранена история предыдущих сборок и прогонов.

## 2026-10-01 — Uno W5100, четыре реле

- [x] RED: сборка нового `test_board_profile` до реализации завершилась ошибкой
  отсутствующего `BoardProfile.h`.
- [x] После реализации набор собирается для `uno_w5100` и `nanoatmega328new`.
- [x] При компиляции проверены число каналов, пины, active LOW, CS и отсутствие
  отображения недопустимого номера канала на GPIO.
- [x] Все 7 Unity-наборов собраны в обоих профилях (14 сборок), без выполнения.
- [x] Собраны четыре обычные прошивки: Nano ENC28J60/W5100/W5500 и Uno W5100.
- [ ] Выполнить 6 общих новых поведенческих тестов на fake-устройстве: STATE/CONFIG из четырёх
  каналов, SET ALL OFF, отказ R5–R8 без GPIO/EEPROM-записей, отказ неверных индексов,
  NC/NO и сохранение восьми каналов у конструктора по умолчанию.
- [x] После уточнения пользователя Uno сохраняет 8 логических каналов, из них
  4 физических и 4 виртуальных. Новый набор повторно собран для Uno и Nano.
- [ ] Выполнить дополнительный Uno-тест: R5–R8 сохраняют программное состояние,
  возвращается восьмиканальный STATE; GPIO физических R1–R4 тест не переключает.
- [ ] Испытать физические GPIO, DHCP/TCP и восстановление связи.

Команда выполнения на подключённой Uno: `pio test -e uno_w5100`.
После тестов вернуть обычную прошивку: `pio run -e uno_w5100 -t upload`.
Ранее сообщённые пользователем **46 passed** относятся к прогону до этих изменений.
Текущий профиль по умолчанию остался Nano ENC28J60; для Uno выбирать профиль явно.

[Распиновка Uno и ограничение SD](../../ethernet-backends.md)

## 2026-10-01 — выбор Ethernet-модуля

Ветка: `codex/ethernet-backends`. Исходный снимок: `3e2e758`.
Реализация и проверки: `fd0be32`.

- [x] RED: 6 проверок `tools/verify_ethernet_backend.ps1` падают до реализации.
- [x] GREEN: 6 проверок проходят после добавления `EthernetBackend.h`.
- [x] Проверены выбор ENC28J60 по умолчанию и явный выбор ENC28J60/W5100/W5500.
- [x] Проверен отказ компиляции при неизвестном или ошибочно написанном селекторе.
- [x] Проверена диагностика соответствия выбранного и обнаруженного чипа.
- [x] Обычные прошивки собраны для всех трёх профилей.
- [x] Существующие 6 Unity-наборов собраны в каждом профиле: 18 сборок без ошибок.
- [x] Пользователь сообщил результат запуска тестов по умолчанию: **46 passed** (2026-10-01).
- [ ] Аппаратная проверка DHCP/TCP/реле на W5100.
- [ ] Аппаратная проверка W5500 и регрессия ENC28J60.
- [ ] Проверка отключения/возврата сети и отсутствия watchdog reset.

Сборка Unity выполнялась с `--without-uploading --without-testing`.
Её результат **SKIPPED** означает, что тесты скомпилированы, но не выполнены.
Это не отменяет ранее записанные результаты старых прогонов ниже.

После этих сборок пользователь запустил тесты по умолчанию и сообщил **46 passed**.
В текущем `platformio.ini` default_envs = `nanoatmega328new` (ENC28J60).
Лог прогона не предоставлен; результат записан со слов пользователя.
Прогон логических тестов не подтверждает работу Ethernet-модуля, DHCP и TCP;
аппаратные сетевые проверки выше остаются открытыми.

Расход статической RAM: ENC28J60 — 1583 байта, W5100/W5500 — 923 байта.
Flash: 26228 и 20860 байт соответственно. Динамическая память не измерена.

[Команды сборки и аппаратной проверки](../../ethernet-backends.md) ·
[Прогресс проекта](../09_implementation_plan/05_project_progress.md)

## История предыдущих этапов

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
- [x] test_get_state_snapshot_for_all_channels
- [x] test_get_state_snap_shot_report_nc_load_when_coil_is_off
- [x] test_get_state_snapshot_report_no_load_off_when_coil_is_off
- [x] test_get_state_snapshot_report_nc_load_off_when_coil_is_on
- [x] test_get_state_snapshot_reports_no_load_on_when_coil_is_on
- [x] FORCED RED test_get_state_snapshot_does_not_write_to_hardware
- [x] WORKED GREEN test_get_state_snapshot_does_not_write_to_hardware
19.09.2026
-[x] FORCED RED   test_set_mode_changes_no_to_nc_without_switching_coil
20.09.2026
-[x] WORKED GREEN   test_set_mode_changes_no_to_nc_without_switching_coil
-[x] FORCED RED test_set_mode_changes_nc_to_no_without_switching_coil
-[x] WORKED GREEN test_set_mode_changes_nc_to_no_without_switching_coil
-[x] цыкличиский тест test_set_mode_changes_only_selected_channel
-[x] FORCED RED test_set_mode_saves_both_eeprom_copies
-[x] WORKED GREEN test_set_mode_saves_both_eeprom_copies
-[x] test_processor_controls_device_and_reports_state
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
```

## CommandProcessor

## CommandProcessor

[x] PING -> PONG
[x] GET STATE -> STATE
[x] Unknow -> ERR
[x] SET Rn ON/OFF -> setLoadState()
[x] SET ALL OFF -> setLoadState(1..8, false)
[x] MODE Rn NC/NO -> setMode()
[x] полный прогон тестов
-[x] FORCED RED test_processor_get_state_reports_load_on
-[x] FORCED GREEN test_processor_get_state_reports_load_on
-[x] WORKED GREEN test_processor_get_state_reports_load_on
-[x] FORCED RED test_processor_get_state_reports_load_off
-[x] WORKED GREEN test_processor_get_state_reports_load_off
-[x] FORCED RED test_processor_get_state_refreches_response
-[x] WORKED GREEN test_processor_get_state_refreches_response
-[x] FORCED RED test_processor_get_state_reports_eight_channels
-[x] WORKED GREEN test_processor_get_state_reports_eight_channels
-[x] WORKED GREEN test_processor_get_state_reports_eight_channels

