### игра и поле

- `main.cpp` — запускает игру
- `application.h` + `application.cpp` — главное меню и настройки новой игры
- `game.h` — запускает уровни и обрабатывает завершение партии
- `battle.h` + `battle.cpp` — проводит ходы и обрабатывает действия роботов
- `battle_state.h` — хранит состояние текущей партии
- `fixed_levels.h`, `random_levels.h`, `endless_levels.h` и `level_builder.h` + `level_builder.cpp` — загружают или строят уровни
- `save_file.h` + `save_file.cpp` — записывает и проверяет сохранение
- `event_log.h` + `event_log.cpp` и `file_log.h` — фильтруют события и пишут логи
- `cell.h` — хранит то что есть на клетке
- `field.h` + `field.cpp` — генерирует карту и размещает объекты
- `factory.h` + `factory.cpp` — считает ходы до спавна и создаёт врагов
- `robot.h` + `robot.cpp` — урон, энергия и прокачка робота
- `bounded_value.h` + `bounded_value.cpp` — для здоровья и энергии ограниченные значения

### экран и управление

- `console_view.h` + `console_view.cpp` — рисует поле, меню и данные игрока
- `configured_view.h` + `configured_view.cpp` — меняет символы и цвета по настройкам
- `game_ui.h` + `game_ui.cpp` — передаёт команды и данные для отображения
- `fog_of_war.h` + `fog_of_war.cpp` — обновляет видимость
- `player_controller.h` + `player_controller.cpp` — читает клавиши и выбирает команду
- `enemy_controller.h` + `enemy_controller.cpp` — решает, куда врагу идти и какую способность применить

### способности

- `ability.h` — общий интерфейс способностей
- `ability_factory.h` + `ability_factory.cpp` — создаёт способности и выбирает их для врагов
- `ability_set.h` + `ability_set.cpp` — добавляет и ищет способности в наборе
- `area_strike.h` + `area_strike.cpp` — бьёт по роботам рядом и перегружает их
- `long_strike.h` + `long_strike.cpp` — бьёт по цели и поджигает её
- `heal.h` + `heal.cpp` — лечит робота, который применил способность
- `teleport.h` + `teleport.cpp` — переносит робота на свободную клетку

### эффекты

- `status.h` — общий интерфейс эффектов
- `status_factory.h` + `status_factory.cpp` — создаёт случайный эффект для клетки
- `status_set.h` + `status_set.cpp` — применяет эффекты и убирает закончившиеся
- `burning.h` + `burning.cpp` — наносит урон в конце хода
- `slow.h` + `slow.cpp` — мешает роботу двигаться
- `overload.h` + `overload.cpp` — блокирует одну попытку применить способность
- `shield.h` + `shield.cpp` — поглощает урон
- `rage.h` + `rage.cpp` — даёт временный бонус к атаке

### предметы

- `item.h` — общий интерфейс предметов
- `item_factory.h` + `item_factory.cpp` — выбирает и создаёт случайный предмет
- `item_pickup.h` + `item_pickup.cpp` — отдаёт подобранный предмет
- `inventory.h` + `inventory.cpp` — добавляет и использует предметы
- `health_kit.h` + `health_kit.cpp` — восстанавливает здоровье
- `energy_cell.h` + `energy_cell.cpp` — восстанавливает энергию
- `attack_boost.h` + `attack_boost.cpp` — временно усиливает атаку
