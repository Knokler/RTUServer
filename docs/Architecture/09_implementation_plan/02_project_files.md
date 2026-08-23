# План структуры файлов проекта

## Основная идея

Каждый крупный модуль должен лежать отдельно.

Нельзя возвращаться к одному большому файлу RelayManager.

## Планируемая структура lib

```text
lib
├── CoreTypes
│   ├── CoreTypes.h
│   └── CoreTypes.cpp
│
├── ConfigStorage
│   ├── ConfigStorage.h
│   └── ConfigStorage.cpp
│
├── RelayHardware
│   ├── RelayHardware.h
│   └── RelayHardware.cpp
│
├── RelayChannel
│   ├── RelayChannel.h
│   └── RelayChannel.cpp
│
├── DeviceController
│   ├── DeviceController.h
│   └── DeviceController.cpp
│
├── StateBuilder
│   ├── StateBuilder.h
│   └── StateBuilder.cpp
│
├── CommandParser
│   ├── CommandParser.h
│   └── CommandParser.cpp
│
├── CommandProcessor
│   ├── CommandProcessor.h
│   └── CommandProcessor.cpp
│
├── CommandHandlers
│   ├── SystemCommandHandler.h
│   ├── SystemCommandHandler.cpp
│   ├── StateCommandHandler.h
│   ├── StateCommandHandler.cpp
│   ├── ChannelCommandHandler.h
│   ├── ChannelCommandHandler.cpp
│   ├── SafetyCommandHandler.h
│   ├── SafetyCommandHandler.cpp
│   ├── ConfigCommandHandler.h
│   └── ConfigCommandHandler.cpp
│
├── NetworkServer
│   ├── NetworkServer.h
│   └── NetworkServer.cpp
│
└── ResetMonitor
    ├── ResetMonitor.h
    └── ResetMonitor.cpp