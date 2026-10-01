# TDD status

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
- [ ] Выполнение Unity-тестов на устройстве в рамках этого этапа.
- [ ] Аппаратная проверка DHCP/TCP/реле на W5100.
- [ ] Аппаратная проверка W5500 и регрессия ENC28J60.
- [ ] Проверка отключения/возврата сети и отсутствия watchdog reset.

Сборка Unity выполнялась с `--without-uploading --without-testing`.
Её результат **SKIPPED** означает, что тесты скомпилированы, но не выполнены.
Это не отменяет ранее записанные результаты старых прогонов ниже.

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

