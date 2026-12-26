[English](README.md) | [Русский](README.ru.md)

# build-your-stl

Изучайте устройство стандартной библиотеки C++, реализуя её компоненты самостоятельно.
Задания независимы и сгруппированы по темам.

**[Каталог заданий](EXERCISES.ru.md)**

## Быстрый старт

Нужны Linux или WSL, Git, компилятор с поддержкой C++20, CMake 3.20 или новее, Python 3.11 или новее и Make или Ninja.

Клонируйте репозиторий и перейдите в его каталог.

```sh
git clone https://github.com/Fleack/build-your-stl.git
cd build-your-stl
```

Начните с [разминки `a + b`](exercises/warmup/add/README.ru.md). Соберите и запустите её тесты из корня репозитория. На заготовке тесты завершатся с ошибкой.

```sh
./bys test add
```

Реализуйте `bys::add` в [`add.hpp`](exercises/warmup/add/include/bys/add.hpp), затем снова соберите и запустите тесты. Когда в итоговой строке появится `0 failed`, переходите к [`bys::find`](exercises/algorithms/find/README.ru.md).

Посмотреть задания и этапы:

```sh
./bys list
./bys list find
./bys test find 1
./bys test find
```

Этап включает проверки предыдущих этапов. Без номера этапа или с аргументом `all` запускаются все тесты задания. CLI использует CMake и сохраняет сборку в `out/bys`. В Windows или если скрипт нельзя запустить напрямую, используйте `python3 bys` (или `python bys`) с теми же аргументами.

Чтобы проверить проект на эталонных реализациях, запустите `./bys check`.

## Документация

- [Инфраструктура заданий](infrastructure/exercises.ru.md)
- [Тестовый фреймворк](infrastructure/test/README.ru.md)
- [Как внести вклад](CONTRIBUTING.ru.md)

Источник идеи — [build-your-own-x](https://github.com/codecrafters-io/build-your-own-x).

## Лицензия

Проект распространяется по лицензии [PolyForm Noncommercial License 1.0.0](LICENSE).
