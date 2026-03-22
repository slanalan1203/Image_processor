# image_processor

Консольное приложение на C++ для обработки изображений в формате BMP.
Проект реализует чтение/запись 24-битного BMP и последовательное применение фильтров без сторонних графических библиотек.

## Что реализовано

- Парсинг аргументов командной строки и построение пайплайна фильтров
- Чтение и запись BMP (`BITMAPINFOHEADER`, 24-bit, без сжатия)
- Базовые фильтры: `-crop`, `-gs`, `-neg`, `-sharp`, `-edge`, `-blur`
- Дополнительный авторский фильтр: `-gradient`
- Обработка ошибочных входных данных через исключения
- Набор тестов для проверки фильтров и парсинга параметров

## Поддерживаемый формат

- Вход: BMP 24-bit, без сжатия, `BITMAPINFOHEADER`
- Выход: BMP 24-bit

## Зависимости

- CMake >= 3.16
- C++ компилятор с поддержкой C++17
- Python 3.8+ (только для функциональных тестов)

Для функциональных тестов:

```bash
python3 -m pip install -r requirements-test.txt
```

## Сборка (только приложение)

```bash
cmake -S . -B build
cmake --build build --target image_processor
```

## Запуск

```bash
./build/image_processor <input.bmp> <output.bmp> [filters...]
```

Пример:

```bash
./build/image_processor test_script/data/lenna.bmp /tmp/output.bmp -crop 800 600 -gs -blur 0.5
```

Фильтры применяются строго в том порядке, в котором переданы в аргументах.

## Фильтры

- `-crop width height`: обрезка до заданных размеров (используется верхняя левая область)
- `-gs`: перевод в оттенки серого
- `-neg`: негатив
- `-sharp`: повышение резкости (свертка 3x3)
- `-edge threshold`: выделение границ (черно-белый результат после порога)
- `-blur sigma`: гауссово размытие
- `-gradient direction function inversion`: дополнительный фильтр градиентного затемнения

Параметры `-gradient`:

- `direction`: `horizontal`, `vertical`, `central`, `diagonal_main`, `diagonal_side`
- `function`: `linear`, `exp`, `parabolic`
- `inversion`: `inv`, `not_inv`

Пример:

```bash
./build/image_processor test_script/data/lenna.bmp /tmp/output.bmp -gradient vertical linear inv
```

## Структура проекта

- `Image/` — чтение/запись BMP и хранение пикселей
- `Color/` — структура цвета
- `Filters/` — реализации фильтров
- `FilterStorage/` — парсинг CLI и очередь фильтров
- `test_script/` — Python-скрипт функционального тестирования на эталонных изображениях
- `Tests/` — unit-тесты на C++
- `Gradient_Filter_Results/` — результаты для проверки фильтра `-gradient`

## Тестирование

### Unit-тесты (C++)

```bash
cmake -S . -B build-tests -DIMAGE_PROCESSOR_BUILD_TESTS=ON
cmake --build build-tests --target image_processor_tests
ctest --test-dir build-tests --output-on-failure
```

При включении `IMAGE_PROCESSOR_BUILD_TESTS=ON` Catch2 подтягивается автоматически через `FetchContent`.

### Функциональные тесты (Python)

```bash
python3 test_script/test_image_processor.py ./build/image_processor
```

Скрипт сравнивает результат обработки с эталонными BMP из `test_script/data`.

## Ограничения и особенности

- Проект не использует сторонние библиотеки для работы с изображениями в runtime
- Проверяется расширение входного файла (`.bmp`)
- При некорректных аргументах выводится `Wrong input`, при проблеме чтения файла — `Wrong file`
