# Трассировка требований

## Назначение

Эта таблица показывает, какое требование где реализуется в архитектуре.

| ID | Требование | Решение | Компонент | Алгоритм | Тест |
|----|------------|---------|-----------|----------|------|
| FR-001 | Устройство должно запускаться безопасно | Безопасная инициализация каналов | MainFirmware, DeviceController | 01_startup_algorithm, 03_device_controller_init_algorithm | Интеграционный тест запуска |
| FR-002 | Устройство должно получать IP через DHCP | DHCP-only сеть | NetworkServer | 01_startup_algorithm | NetworkServer tests |
| FR-003 | Устройство должно принимать TCP-команды | TCP server | NetworkServer, CommandProcessor | 02_main_loop_algorithm, 05_command_processor_algorithm | NetworkServer tests |
| FR-004 | Устройство должно работать с каналами | Архитектура каналов | DeviceController, Channel | 03_device_controller_init_algorithm | DeviceController tests |
| FR-005 | Релейный канал должен управлять нагрузкой через логическое состояние | Логическое состояние нагрузки | RelayChannel | 07_relay_channel_set_logical_state_algorithm | RelayChannel tests |
| FR-006 | Устройство должно возвращать полное состояние | Единый снимок состояния | StateBuilder | 10_get_state_algorithm | StateBuilder tests |
| SR-001 | Клиент не должен управлять катушкой напрямую | Запрет прямого управления катушкой | CommandParser, RelayChannel, RelayHardware | 06_set_channel_state_algorithm, 07_relay_channel_set_logical_state_algorithm | CommandParser tests, RelayChannel tests |
| SR-002 | TOGGLE запрещён | Запрет неидемпотентных команд | CommandParser | 05_command_processor_algorithm | CommandParser forbidden command tests |
| SR-003 | SET ALL ON запрещён | Запрет массового включения | CommandParser | 05_command_processor_algorithm | CommandParser forbidden command tests |
| SR-004 | SET ALL OFF разрешён только как логическое выключение | Безопасное массовое действие | SafetyCommandHandler, DeviceController | 08_set_all_off_algorithm | DeviceController tests |
| SR-005 | MODE Rn NC/NO не должен переключать реле | Конфигурация отдельно от управления | ConfigCommandHandler, RelayChannel, ConfigStorage | 09_set_connection_mode_algorithm | RelayChannel tests |
| ST-001 | EEPROM хранит только конфигурацию | EEPROM не хранит runtime | ConfigStorage | 04_config_storage_load_algorithm | ConfigStorage tests |
| ST-002 | Конфигурация EEPROM хранится двумя копиями | Двойная EEPROM-маска | ConfigStorage | 04_config_storage_load_algorithm | ConfigStorage tests |
| ST-003 | При ошибке EEPROM используется безопасная конфигурация | MemoryStatus FAULT | ConfigStorage, DeviceController | 04_config_storage_load_algorithm | ConfigStorage tests |
| ST-004 | EEPROM не лечится автоматически | Запрет автоперезаписи | ConfigStorage | 04_config_storage_load_algorithm | ConfigStorage tests |