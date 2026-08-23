# План перехода от старого кода

## Цель

Заменить старую релейную реализацию новой архитектурой каналов.

## Этап 1 — не трогать рабочий старый код без необходимости

Перед переписыванием сохранить текущую рабочую версию.

Старый код можно оставить как reference, но не развивать его дальше.

## Этап 2 — создать CoreTypes

Сначала создаются общие типы.

Они не зависят от Arduino GPIO, EEPROM и сети.

## Этап 3 — создать ConfigStorage

После CoreTypes создаётся ConfigStorage.

Он проверяется unit test через FakeEeprom.

## Этап 4 — создать RelayHardware

RelayHardware создаётся отдельно.

На тестах используется FakeRelayHardware.

## Этап 5 — создать RelayChannel

RelayChannel реализует главную логику NC/NO.

Он проверяется unit test.

## Этап 6 — создать DeviceController

DeviceController собирает несколько RelayChannel.

Он проверяется unit test.

## Этап 7 — создать CommandParser

CommandParser должен правильно принимать только разрешённые команды и отклонять запрещённые.

## Этап 8 — создать CommandProcessor

CommandProcessor связывает Parser, Handler и DeviceController.

## Этап 9 — подключить NetworkServer

Сеть подключается после того, как логика команд уже проверена тестами.

## Этап 10 — заменить main.cpp

После проверки модулей main.cpp становится простым файлом запуска.