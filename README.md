# Курсовая работа по программированию
Группа ПИ-52, студент - Ворожцов Максим. Тема: Система автоматизации работы курьерской службы.

## Лабораторная работа № 2: Классы, агрегация и композиция

Реализованы базовые сущности курьерской службы в каталоге `src_cpp/`:
- `Cargo` (`cargo.hpp`, `cargo.cpp`) — груз, часть заказа (композиция).
- `Courier` (`courier.hpp`, `courier.cpp`) — курьер, независимый исполнитель (агрегация).
- `Order` (`order.hpp`, `order.cpp`) — заказ, связывающий груз и курьера.

### Сборка и запуск
```bash
g++ -std=c++17 src_cpp/main.cpp src_cpp/cargo.cpp src_cpp/courier.cpp src_cpp/order.cpp -o app
./app
```

## Лабораторная работа № 3: Умные указатели (C++)

Обычные указатели в `src_cpp/` заменены умными указателями:

- `Order` хранит наблюдателя `std::weak_ptr<Courier>` (агрегация, заказ не владеет курьером);
- объекты создаются через `std::make_unique` и `std::make_shared`;
- динамические массивы заменены на `std::unique_ptr<Order[]>` и `std::array<std::unique_ptr<Courier>, N>`;
- композиция `Order` → `Cargo` по-прежнему выражена полем по значению.

### Сборка и запуск
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic src_cpp/main.cpp src_cpp/cargo.cpp src_cpp/courier.cpp src_cpp/order.cpp -o app
./app
```
