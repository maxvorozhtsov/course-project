# Курсовая работа по программированию
Группа ПИ-52, студент - Ворожцов Максим. Тема: Система автоматизации работы курьерской службы.

## Лабораторная работа № 3: Умные указатели (C++)
Обычные указатели заменены умными (`unique_ptr`, `shared_ptr`, `weak_ptr`).

## Лабораторная работа № 4: Наследование (C++)
Иерархия `BaseOrder` → `StandardOrder`, `ExpressOrder`, `PickupOrder`, тарифная зона `DeliveryZone`.

## Лабораторная работа № 5: Полиморфизм (C++)
Интерфейсы `ITrackable`, `ICostPolicy`; множественное наследование; раннее/позднее связывание; `dynamic_cast`; конфигурирование поведения; исключения.

## Лабораторная работа № 6: Статический полиморфизм (C++20)

- `order_queries.hpp/.cpp` — перегрузка функций `FindOrder(const OrderCatalog<BaseOrder>&, std::string_view)` (поиск по адресу) и `FindOrder(const OrderCatalog<BaseOrder>&, BaseOrder::IdType)` (поиск по номеру).
- `money.hpp/.cpp` — класс денежной суммы `Money`: перегружены `+`, `+=`, `*`, `*=`, `==`, `<=>`, а также дружественный `operator<<`.
- `delivery_zone.hpp` — для `DeliveryZone` перегружены `==` и `<=>` (сравнение по названию и ставке).
- `base_order.hpp/.cpp` — свободный `operator<<(std::ostream&, const BaseOrder&)`, который выводит описание настоящего типа через виртуальный `Describe()`.
- `algorithms.hpp` — шаблонная функция `Percent<T>(T part, T whole)` с концептом `concept Numeric = std::integral<T> || std::floating_point<T>`; вызов с `std::string` закомментирован в `main.cpp` и не компилируется.
- `order_catalog.hpp` — шаблонный класс `OrderCatalog<T>` с ограничением `requires std::derived_from<T, BaseOrder>`: обычные методы `Add()`, `Size()`, `operator[]`, `TotalCost()`, `ReleaseAll()`, `Items()` и шаблонный метод `TakeAll<U>()` с ограничением `requires std::derived_from<U, T>`; используется с типами `BaseOrder`, `StandardOrder`, `ExpressOrder`.
- `main.cpp` — демонстрация перегрузки, операторов, `operator<<`, шаблонной функции и шаблонного класса.

## Лабораторная работа № 7: Контейнеры, алгоритмы и лямбда-функции (C++20)

- `dispatch.hpp/.cpp` — демонстрация стандартных контейнеров и алгоритмов:
  - `std::vector<std::unique_ptr<BaseOrder>>` — заказы базового и производных классов (`DispatchService`);
  - `std::array<Money, 3>` — фиксированные тарифы хранения;
  - `std::list<std::string>` — очередь получателей на выдачу (вставка/удаление в середине);
  - `std::map<std::string, Money>` — долги получателей с обходом по алфавиту;
  - `std::span<const Money>` — функция `TotalFees()` для массива, вектора и его части;
  - алгоритмы `min_element`, `max_element`, `find`, `find_if`, `copy`, `copy_if`, `remove_if` + `erase`, `erase_if`, `sort`, `transform`, `any_of`, а также `std::views::filter` и `std::views::transform`;
  - `std::variant<Cash, Card, Waiver>` и `std::visit` (перегрузка `Overloaded` и обобщённая лямбда);
  - захват переменных по значению и по ссылке, захват `[this]` в методе `CountOverdueTasks()`;
  - `LateFeeCalculator` с полем `std::function<Money(int)>` и заменой политики лямбдой;
  - обобщённая лямбда `printAll` для вывода контейнеров разных типов.
- `order_catalog.hpp`, `order_queries.cpp` — ручные циклы заменены на `std::accumulate`, `std::ranges::move`, `std::ranges::find_if`.
- `main.cpp` — демонстрация контейнеров, алгоритмов, `std::variant`, захвата переменных, `std::function` и обобщённой лямбды.

### Сборка и запуск (стандарт C++20)
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic src_cpp/*.cpp -o app
./app
```
