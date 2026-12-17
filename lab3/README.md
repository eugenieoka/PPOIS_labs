# Лабораторная работа №3 — Система управления библиотекой

Домен: **система управления библиотекой**. Реализована объектная модель библиотеки:
каталог изданий, книжный фонд и экземпляры, читатели и библиотечные карты, выдача,
возврат, бронирования, штрафы, сотрудники, уведомления, отзывы, закупки и аналитика.

Работа оформлена как отдельный проект `lab3/` в общем репозитории лабораторных работ.
Код домена не зависит от консольного интерфейса: CLI использует только публичные
заголовки `include/library/...`.

## Состав проекта

```text
lab3/
├── CMakeLists.txt
├── .clang-format
├── README.md
├── include/library/         публичные заголовки домена
│   ├── core/
│   ├── exceptions/
│   └── ...                  модули домена
├── src/                     реализация домена
├── cli/                     консольное меню
└── tests/                   GoogleTest-тесты
```

## Сборка, тесты и запуск

Из корня репозитория:

```bash
cmake -S lab3 -B build/lab3 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/lab3 --parallel
ctest --test-dir build/lab3 --output-on-failure
```

Проверка покрытия и статический анализ:

```bash
gcovr -r . --filter 'lab3/src/' --exclude-unreachable-branches \
  --fail-under-line 90 --print-summary build/lab3

cppcheck --enable=warning,performance,portability --error-exitcode=1 \
  --std=c++17 --suppress=missingIncludeSystem -I lab3/include lab3/src
```

## Доменные классы

### core — базовые типы

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `Address` | `street`, `city`, `postalCode`, `building` | `format`, `sameCity` | значение в читателях, издательствах, библиотеке |
| `ContactInfo` | `email`, `phone` | `updateEmail`, `updatePhone`, `maskedEmail`, `equals` | значение в читателях, издательствах, сотрудниках |
| `ISBN` | `value` | `isValid`, `isIsbn13`, `format`, `operator==` | значение в `Book` |
| `LibraryDate` | `day`, `month`, `year` | `isValidDate`, `isBefore`, `isAfter`, `sameDay`, `addDays`, `daysUntil`, `toString` | значение в картах, выдачах, бронированиях, событиях |
| `Money` | `amountInCents`, `currency` | `add`, `subtract`, `multiply`, `isNegative`, `isZero`, `format`, `operator==` | значение в штрафах, платежах, стоимости замены |
| `PersonName` | `firstName`, `lastName` | `fullName`, `initials`, `shortName`, `sameAs` | значение в авторах, читателях, сотрудниках |

### catalog — каталог изданий

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `Author` | `authorId`, `name`, `biography`, `country` | `matches`, `summary`, `isForeignFor` | содержит `PersonName` |
| `Publisher` | `publisherId`, `name`, `address`, `contact` | `updateContact`, `label` | содержит `Address`, `ContactInfo` |
| `Genre` | `code`, `name`, `description` | `matches`, `label` | значение в `CatalogItem` |
| `CatalogItem` | `itemId`, `title`, `publisher`, `genre`, `publicationYear`, `language`, `replacementPrice` | `itemType`, `isDigital`, `matchesAuthor`, `citation`, `summary`, `ageInYears`, `replacementFee` | базовый класс изданий, ссылается на `Publisher`, `Genre`, `Money` |
| `Book` | `isbn`, `authors`, `pages`, `edition`, `binding` | `addAuthor`, `primaryAuthor`, `authorNames`, `matchesAuthor`, `itemType`, `citation` | наследует `CatalogItem`, содержит `ISBN`, `Author` |
| `RareBook` | `estimatedValue`, `insuranceRequired`, `restorationNotes` | `insurancePremium`, `requiresSpecialHandling`, `itemType`, `summary` | наследует `Book`, содержит `Money` |
| `AudioBook` | `durationMinutes`, `narrator`, `mediaFormat` | `listeningHours`, `isLongListen`, `itemType`, `summary` | наследует `Book` |
| `Periodical` | `issueNumber`, `frequency`, `issueDate` | `nextIssueDate`, `isCurrent`, `itemType`, `summary` | наследует `CatalogItem`, содержит `LibraryDate` |
| `ElectronicResource` | `resourceUrl`, `fileFormat`, `sizeMb`, `licenseCount` | `isDigital`, `canProvide`, `itemType`, `summary` | наследует `CatalogItem` |
| `SearchCriteria` | `keyword`, `authorName`, `genreCode`, `yearFrom`, `yearTo` | `withKeyword`, `withAuthor`, `withGenre`, `withYearRange`, `isEmpty`, `matches`, `describe` | проверяет `CatalogItem` |
| `LibraryCatalog` | `items` | `addItem`, `removeItem`, `findById`, `findByTitle`, `findByAuthor`, `findByIsbn`, `search`, `countByType`, `totalItems`, `clear` | агрегирует `CatalogItem`, использует `SearchCriteria`, `ISBN` |

## Исключения

Все исключения находятся в `include/library/exceptions/` и наследуются от
`LibraryException`, который, в свою очередь, наследуется от `std::runtime_error`.

| Исключение | Когда возникает |
|---|---|
| `LibraryException` | базовое исключение домена |
| `InvalidDateException` | несуществующая календарная дата или выход за диапазон |
| `InvalidMoneyException` | нечисловая сумма, неверный код валюты, несовпадение валют |
| `InvalidIsbnException` | неверная длина, символы или контрольная сумма ISBN |
| `InvalidContactException` | некорректные email или телефон |
| `InvalidPersonNameException` | пустые имя или фамилия |
| `InvalidAddressException` | пустые поля адреса |

## CI и релиз

Workflow `.github/workflows/ci3.yml` собирает `lab3`, запускает тесты, проверяет
покрытие строк не ниже 90% через `gcovr`, запускает `cppcheck`, а после появления
CLI собирает `library_cli` и публикует архив в GitHub Releases.
