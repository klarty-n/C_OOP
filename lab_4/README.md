# Лабораторная работа 4, вариант 20

Мир F — электроника. Индивидуальное задание: полиморфное копирование
`std::unique_ptr<Component> clone() const` (паттерн «Прототип»).

## Контракт классов

| Класс | Поля и операции |
|---|---|
| `Component` | Абстрактная база: чисто виртуальные `metric() const`, `print(out) const`, `read(in)`, `clone() const`; виртуальный деструктор |
| `Resistor` | `R` (Ом), `tol` (%); `metric() = R`; `tolerance()` |
| `Capacitor` | `C` (Ф), `polar`; `metric() = 1 / (2πfC)`; `isElectrolytic()` |
| `Inductor` | `L` (Гн), `air_core`; `metric() = 2πfL`; `isAirCore()` |
| `ComponentCollection` | Динамический массив `Component**`; `add`, `remove`, `clear`, `operator[]`, `size`, `empty`, `totalMetric`; правило пяти |

Частота `f` общая, по умолчанию 1000 Гц; задаётся через `Component::setFrequency`.
Параметры конечные: `R >= 0`, `0 <= tol <= 100`, `C > 0`, `L >= 0`, `f > 0`.
Недопустимые параметры конструктора вызывают `std::invalid_argument`.

- Виртуальные методы обеспечивают поведение конкретного типа; переопределения
  помечены `override`. Специфичные методы в `main` вызываются после `dynamic_cast`
  с проверкой указателя.
- Метрика, вывод, клонирование и получение характеристик — `const`, поскольку
  не меняют поля объекта; ввод меняет поля. Передача по ссылкам исключает срезку.
- Коллекция принимает владение через `unique_ptr`, хранит обычные указатели
  и удаляет компоненты через виртуальный деструктор. Деструктор освобождает и массив.
  Копирование глубокое через `clone()`, перемещение оставляет источник пустым.
  Поля самих компонентов копируются сгенерированными операциями; частота остаётся общей.
- Свободные `operator<<` и `operator>>` делегируют `print` и `read`.
  `explicit operator double()` возвращает метрику; `operator==` сравнивает
  только метрики: `abs(a.metric() - b.metric()) <= 1e-6`.

## Ввод и вывод

| Объект | Простой ввод | Формат вывода |
|---|---|---|
| `Resistor` | `100 5` | `Resistor: R=100 tol=5 metric=100` |
| `Capacitor` | `0.000001 1` | `Capacitor: C=... polar=... metric=...` |
| `Inductor` | `0.01 1` | `Inductor: L=... air_core=... metric=...` |

Флаги вводятся как `0`/`1`; любое ненулевое целое нормализуется в `true`.
Ввод также принимает полный формат вывода в существующий объект того же типа.
Напечатанная метрика считывается, но вычисляется заново по полям и текущей частоте.
Вывод использует обычные настройки потока, поэтому числа могут округляться.
При ошибке ввода устанавливается `failbit`, объект сохраняется.
В `main` три исходных компонента заданы в коде, параметры клона резистора вводятся с клавиатуры.

## Структура и сборка

`src/` — классы, `tests/test_electronics.cpp` — 10 основных тестов Google Test,
`main.cpp` — демонстрация, `CMakeLists.txt` — отдельные цели приложения и тестов.
Нужны C++20 и CMake 3.20+; Google Test подключается через установленный пакет
или FetchContent. Флаги предупреждений: `-Wall -Wextra -Wpedantic`.

Из корня репозитория, Windows/MinGW:

```bash
cmake -S lab_4 -B lab_4/build -G "MinGW Makefiles"
cmake --build lab_4/build --parallel 4
ctest --test-dir lab_4/build --output-on-failure
./lab_4/build/lab_4.exe
```

На Linux/macOS убрать `-G "MinGW Makefiles"`, запускать `./lab_4/build/lab_4`.

Проверка ASan/UBSan и утечек LSan на Linux с поддерживающим их компилятором:

```bash
cmake -S lab_4 -B lab_4/build-asan -DENABLE_SANITIZERS=ON
cmake --build lab_4/build-asan --parallel 4
ASAN_OPTIONS=detect_leaks=1 ctest --test-dir lab_4/build-asan --output-on-failure
```

В текущем окружении MinGW проверка санитайзерами не выполнена: отсутствуют нужные библиотеки.
