# StockTradingGame

Клиент-серверный проект на C++ для загрузки и отображения свечей.

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/6d4e5c87-f730-49ba-89c8-8c4df498ed63" />


## Что есть

- `StockTradingGame` — GUI-клиент на `GLFW + ImGui + ImPlot`
- `StockTradingGameServer` — HTTP-сервер с разделенным получением данных:
  + новые данные парсятся через Yahoo Finance
  + старые в кешэ/хранилище на PostgreSQL
- `StockTradingGame_tests` — тесты на `Catch2`


## Стек

- CMake
- C++23
- OpenGL
- GLFW
- ImGui
- ImPlot
- libcurl
- cpp-httplib
- nlohmann/json
- PostgreSQL
- Catch2

## Сборка

Нужны:

- CMake
- компилятор с поддержкой C++23
- OpenGL
- PostgreSQL client libraries и headers


## Запуск

Сначала запустить PostgreSQL и создать бд:

- бд: `stock_trading_game`
- строка подключения в коде сейчас захардкожена в `server/ServerLoop.cpp`
  
Потом:
подвязать Postgre к проекту 

__НА МОЁМ ПРИМЕРЕ, У ВАС МОЖЕТ БЫТЬ ИНАЧЕ, МОЖЕТ ПРИВЯЗАТЬСЯ БЕЗ ЯВНОГО ОБЪЯВЛЕНИЯ__

Cmake options:

-DPostgreSQL_INCLUDE_DIR="D:/POSTGRESQL/include" -DPostgreSQL_LIBRARY="D:/POSTGRESQL/lib/libpq.lib"

для Сервера и Тестов Env variables:

PATH=D:\POSTGRESQL\bin 


Сервер по умолчанию слушает `http://127.0.0.1:8080`.

__После этого можно запускать клиент__

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/0114adee-0168-4df9-bd37-03757ba5da15" />


В клиенте указываются:

- тикер, например `AAPL`
- дата начала в формате `YYYY-MM-DD`
- дата конца в формате `YYYY-MM-DD`

## API

```http
GET /api/candles?symbol=AAPL&start=2023-01-01&end=2023-01-10
```

Ответы:

- `200` — успех
- `400` — нет обязательных параметров или неверный формат даты
- `500` — ошибка на стороне сервера

## Тесты

```bash
./build/StockTradingGame_tests
```

Часть тестов использует сеть, а серверные тесты зависят от доступного PostgreSQL.
