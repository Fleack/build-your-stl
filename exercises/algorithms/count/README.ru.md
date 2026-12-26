[English](README.md) | [Русский](README.ru.md)

# `bys::count`

Реализуйте подсчёт совпадений в [include/bys/count.hpp](include/bys/count.hpp).

- [`std::count` на cppreference](https://en.cppreference.com/cpp/algorithm/count)
- [`std::count` в проекте стандарта C++20](https://timsong-cpp.github.io/cppwp/n4861/alg.count)

**Вход.** Два входных итератора `first` и `last`, задающие диапазон `[first, last)`, и значение для сравнения.

**Результат.** Число элементов, для которых `*iterator == value` истинно. Тип результата — `difference_type` итератора.

## Сборка и запуск тестов

Проверяйте реализацию по этапам из корня проекта.

1. Подсчёт совпадений, пустые диапазоны и соблюдение границ.
2. Константные элементы, однопроходные итераторы, разные типы значений и тип разности итератора.
3. Поддержка constexpr и точное число сравнений.

```sh
./bys list count
./bys test count 1
```

Команда `./bys test count` запускает все этапы.
