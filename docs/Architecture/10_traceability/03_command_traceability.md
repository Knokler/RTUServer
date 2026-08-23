# Трассировка команд

## Разрешённые команды

| Команда | Группа | Обработчик | Основной компонент | Меняет состояние? | Меняет EEPROM? | Тест |
|---|---|---|---|---|---|---|
| PING | SYSTEM | SystemCommandHandler | CommandProcessor | нет | нет | CommandParser, CommandProcessor |
| GET STATE | STATE | StateCommandHandler | StateBuilder | нет | нет | StateBuilder, CommandProcessor |
| SET Rn ON | CHANNEL | ChannelCommandHandler | DeviceController, RelayChannel | да | нет | RelayChannel, DeviceController |
| SET Rn OFF | CHANNEL | ChannelCommandHandler | DeviceController, RelayChannel | да | нет | RelayChannel, DeviceController |
| SET ALL OFF | SAFETY | SafetyCommandHandler | DeviceController | да | нет | DeviceController |
| MODE Rn NC | CONFIG | ConfigCommandHandler | RelayChannel, ConfigStorage | нет | да | RelayChannel, ConfigStorage |
| MODE Rn NO | CONFIG | ConfigCommandHandler | RelayChannel, ConfigStorage | нет | да | RelayChannel, ConfigStorage |

## Запрещённые команды

| Команда | Причина запрета | Где отклоняется | Тест |
|---|---|---|---|
| TOGGLE Rn | не задаёт конечное состояние | CommandParser | Forbidden command tests |
| TOGGLE ALL | массовое переключение | CommandParser | Forbidden command tests |
| SET ALL ON | опасное массовое включение | CommandParser | Forbidden command tests |
| MODE ALL NC | массовое изменение конфигурации | CommandParser | Forbidden command tests |
| MODE ALL NO | массовое изменение конфигурации | CommandParser | Forbidden command tests |
| COIL Rn ON | прямое управление катушкой | CommandParser | Forbidden command tests |
| COIL Rn OFF | прямое управление катушкой | CommandParser | Forbidden command tests |
| COIL ALL ON | прямое массовое управление катушками | CommandParser | Forbidden command tests |
| COIL ALL OFF | прямое массовое управление катушками | CommandParser | Forbidden command tests |
| EEPROM RESET | опасная сервисная команда по сети | CommandParser | Forbidden command tests |
| TEST WDT | опасная сервисная команда по сети | CommandParser | Forbidden command tests |
| REBOOT | опасная сервисная команда по сети | CommandParser | Forbidden command tests |