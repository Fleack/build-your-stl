[English](README.md) | [Русский](README.ru.md)

# `bys::find`

Реализуйте линейный поиск в [include/bys/find.hpp](include/bys/find.hpp).

- [`std::find` на cppreference](https://en.cppreference.com/cpp/algorithm/find)
- [`std::find` в проекте стандарта C++20](https://timsong-cpp.github.io/cppwp/n4861/alg.find)

**Вход.** Два входных итератора `first` и `last`, задающие диапазон `[first, last)`, и искомое значение.

**Результат.** Итератор на первый элемент, для которого `*iterator == value` истинно, или `last`, если совпадений нет.

## Сборка и запуск тестов

Проверяйте реализацию по этапам из корня проекта.

1. Базовый поиск, включая пустой диапазон, отсутствие элемента и первое совпадение.
2. Константные элементы, однопроходные итераторы и сравнение разных типов.
3. Поддержка `constexpr` и ограничение числа сравнений.

```sh
./bys test find 1
./bys test find 2
./bys test find 3
```

Команда `./bys test find` запускает все этапы.
