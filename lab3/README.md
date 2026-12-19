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

## Консольный интерфейс

CLI реализован в `lab3/cli/` (`main.cpp`, `CliApplication.h`, `CliApplication.cpp`) и
отделён от домена: он использует только публичные заголовки `include/library/...` и
фасад `Library`. При наличии `cli/main.cpp` CMake собирает цель `library_cli`:

```bash
./build/lab3/library_cli
```

Главное меню предоставляет разделы:

- **Каталог изданий** — добавление книги, просмотр, поиск по названию, удаление;
- **Книжный фонд** — регистрация экземпляра, просмотр, отправка в ремонт;
- **Читатели** — регистрация взрослого, студента или ребёнка, просмотр, блокировка;
- **Выдача и возврат** — выдача на дом и в читальный зал, продление, возврат, активные выдачи;
- **Штрафы и платежи** — просмотр штрафов, оплата, история платежей;
- **Бронирования** — создание, готовность к выдаче, отмена, список бронирований;
- **Сотрудники** — найм каталогизатора, библиотекаря выдачи или главного библиотекаря,
  просмотр и деактивация;
- **Отзывы** — добавление отзыва и просмотр отзывов издания со средним рейтингом;
- **Закупки** — создание, утверждение, заказ, приём и отклонение заявок;
- **Уведомления** — просмотр, напоминания о скором возврате и просрочке, отметка прочитанными;
- **Аналитика и отчёт** — построение отчёта и просмотр журнала событий;
- **Загрузить демо-данные** — заполняет библиотеку изданиями, экземплярами, читателями,
  сотрудниками, выдачей, отзывом, бронью и заявкой для быстрой демонстрации.

Даты вводятся в формате `dd.mm.yyyy`; пустой ввод принимает значение по умолчанию из
квадратных скобок. Некорректный ввод и ошибки домена перехватываются и выводятся как
сообщение `Ошибка: ...`, после чего программа возвращается в меню.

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

### inventory — книжный фонд

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `BookCopy` | `copyId`, `item`, `inventoryNumber`, `condition`, `status`, `shelfCode`, `acquiredOn` | `isAvailable`, `conditionLabel`, `borrow`, `returnCopy`, `sendToRepair`, `completeRepair`, `markLost`, `withdraw`, `relocate` | ссылается на `CatalogItem`, содержит `LibraryDate` |
| `Shelf` | `shelfId`, `code`, `capacity`, `copyIds` | `freeSlots`, `isFull`, `contains`, `placeCopy`, `removeCopy` | хранит идентификаторы `BookCopy` |
| `Bookcase` | `bookcaseId`, `name`, `shelves` | `addShelf`, `findShelfByCode`, `totalCapacity`, `freeCapacity` | содержит `Shelf` |
| `LibraryHall` | `hallId`, `name`, `bookcases` | `addBookcase`, `findBookcase`, `totalCapacity`, `freeCapacity` | содержит `Bookcase` |
| `InventoryRegistry` | `copies` | `registerCopy`, `findCopy`, `findCopyByInventoryNumber`, `availableCopiesFor`, `copiesByStatus`, `copiesByCondition`, `relocateCopy`, `markLost`, `countByStatus`, `totalCopies`, `clear` | агрегирует `BookCopy` |
| `DamageReport` | `reportId`, `copyId`, `description`, `reportedOn`, `repairCost`, `resolved` | `isOpen`, `resolve`, `summary` | содержит `LibraryDate`, `Money` |
| `RestorationJob` | `jobId`, `copyId`, `restorerName`, `startedOn`, `completedOn`, `cost`, `completed` | `complete`, `durationDays`, `isOverdue`, `summary` | содержит `LibraryDate`, `Money` |

### members — читатели и бронирования

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `LibraryCard` | `cardNumber`, `memberId`, `issuedOn`, `expiresOn`, `active` | `isValidOn`, `isExpiredOn`, `renew`, `deactivate`, `activate` | содержит `LibraryDate` |
| `Member` | `memberId`, `card`, `name`, `address`, `contact`, `status`, `registeredOn` | `borrowLimit`, `loanDays`, `membershipClass`, `discountFine`, `isActive`, `canBorrowOn`, `suspend`, `reinstate`, `close`, `expireCardIfNeeded`, `renewCard`, `updateContact` | содержит `LibraryCard`, `PersonName`, `Address`, `ContactInfo` |
| `AdultMember` | `occupation`, `employer` | `isEmployed`, `borrowLimit`, `loanDays`, `membershipClass` | наследует `Member` |
| `StudentMember` | `university`, `studentId`, `discountRate` | `borrowLimit`, `loanDays`, `membershipClass`, `discountFine` | наследует `Member` |
| `ChildMember` | `guardianName`, `guardianContact` | `requiresGuardian`, `borrowLimit`, `loanDays`, `membershipClass` | наследует `Member` |
| `MemberRegistry` | `members` | `registerMember`, `findById`, `findByCardNumber`, `suspendMember`, `reinstateMember`, `closeMember`, `renewCard`, `activeMembers`, `countByStatus`, `totalMembers`, `clear` | агрегирует `Member` |
| `Reservation` | `reservationId`, `memberId`, `itemId`, `createdAt`, `expiresOn`, `status` | `isActive`, `markReady`, `fulfill`, `cancel`, `isExpiredOn`, `expireIfDue` | содержит `LibraryDate` |
| `ReservationQueue` | `reservations` | `addReservation`, `findById`, `cancel`, `markNextReady`, `expireDue`, `hasActiveFor`, `activeCount` | агрегирует `Reservation` |

### circulation — выдача, возврат и штрафы

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `FineSchedule` | `dailyRate`, `maxFine`, `graceDays`, `lostItemMultiplier` | `hasGracePeriod`, `fineFor`, `lostItemCharge` | содержит `Money` |
| `Loan` | `loanId`, `copyId`, `memberId`, `borrowedOn`, `dueOn`, `returnedOn`, `renewals`, `status` | `isActive`, `canRenew`, `markReturned`, `renew`, `isOverdueOn`, `daysOverdueOn`, `calculateFine`, `maxRenewals`, `renewalDays`, `loanType` | базовый класс выдач, содержит `LibraryDate`, ссылается на `BookCopy`, `Member`, `FineSchedule` |
| `HomeLoan` | `renewalLimit` | `maxRenewals`, `loanType` | наследует `Loan` |
| `ReadingRoomLoan` | `roomNumber` | `isInHouse`, `maxRenewals`, `renewalDays`, `loanType` | наследует `Loan` |
| `InterlibraryLoan` | `partnerLibrary`, `requestFee`, `arrivalDate` | `matchesPartner`, `maxRenewals`, `loanType` | наследует `Loan`, содержит `Money`, `LibraryDate` |
| `Fine` | `fineId`, `memberId`, `loanId`, `amount`, `issuedOn`, `status` | `isOutstanding`, `pay`, `waive`, `summary` | содержит `Money`, `LibraryDate` |
| `FeePayment` | `paymentId`, `fineId`, `amount`, `method`, `paidOn`, `status` | `isSuccessful`, `process`, `refund`, `summary` | содержит `Money`, `LibraryDate` |
| `FineLedger` | `fines`, `payments` | `issueFine`, `findFine`, `payFine`, `waiveFine`, `outstandingForMember`, `outstandingFines`, `totalCollected` | агрегирует `Fine`, `FeePayment` |
| `CirculationDesk` | `loans`, `nextLoanId`, `inventory` | `checkout`, `startReadingRoomLoan`, `renewLoan`, `acceptReturn`, `findLoan`, `activeLoans`, `activeLoansForMember`, `overdueLoans`, `loansForCopy`, `totalLoans` | агрегирует `Loan`, использует `InventoryRegistry` |

### engagement — уведомления, отзывы и закупки

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `Notification` | `notificationId`, `memberId`, `type`, `subject`, `message`, `createdOn`, `read` | `isUnread`, `isUrgent`, `preview`, `markRead` | содержит `LibraryDate`, `NotificationType` |
| `NotificationService` | `notifications`, `nextNotificationId` | `send`, `notifyDueSoon`, `notifyOverdue`, `notifyReservationReady`, `unreadFor`, `markAllRead`, `totalSent` | агрегирует `Notification`, использует `Loan`, `Reservation` |
| `BookReview` | `reviewId`, `memberId`, `itemId`, `rating`, `comment`, `submittedOn` | `isPositive`, `matchesItem`, `updateRating`, `summary` | содержит `LibraryDate` |
| `ReviewCollector` | `reviews`, `nextReviewId` | `submitReview`, `findById`, `reviewsForItem`, `reviewsByMember`, `averageRatingFor`, `positiveReviewsFor`, `removeReview`, `totalReviews` | агрегирует `BookReview` |
| `AcquisitionRequest` | `requestId`, `title`, `authorName`, `publisherName`, `quantity`, `estimatedCost`, `requestedBy`, `requestedOn`, `status`, `approvedOn`, `receivedOn` | `isOpen`, `approve`, `markOrdered`, `receive`, `reject`, `totalCost`, `summary` | содержит `Money`, `LibraryDate`, `AcquisitionStatus` |
| `AcquisitionsDesk` | `requests`, `nextRequestId` | `submitRequest`, `findById`, `approve`, `reject`, `markOrdered`, `receive`, `requestsByStatus`, `openRequests`, `totalEstimatedCost`, `totalRequests` | агрегирует `AcquisitionRequest` |

### analytics — события, статистика и отчёты

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `LibraryEvent` | `eventId`, `type`, `entityId`, `description`, `occurredOn` | `matchesType`, `matchesEntity`, `isMemberEvent`, `isLoanEvent`, `isFinancialEvent`, `isReservationEvent`, `isCopyEvent`, `summary` | содержит `LibraryDate`, `EventType` |
| `EventLog` | `events`, `nextEventId` | `record`, `findById`, `eventsOfType`, `eventsForEntity`, `recentEvents`, `countOfType`, `totalEvents`, `clear` | агрегирует `LibraryEvent` |
| `CollectionStatistics` | `catalogItems`, `totalCopies`, `availableCopies`, `onLoanCopies`, `inRepairCopies`, `lostCopies`, `withdrawnCopies` | `snapshot`, `availableRate`, `unavailableCopies`, `hasAvailableCopies`, `summary` | снимок `LibraryCatalog`, `InventoryRegistry` |
| `CirculationStatistics` | `totalLoans`, `activeLoans`, `returnedLoans`, `overdueLoans`, `totalRenewals`, `finesIssued`, `outstandingFines`, `collectedFines` | `snapshot`, `overdueRate`, `averageRenewalsPerLoan`, `fineCollectionRate`, `hasOverdueLoans`, `summary` | снимок `CirculationDesk`, `FineLedger` |
| `LibraryReport` | `title`, `generatedOn`, `collection`, `circulation`, `totalMembers`, `activeMembers` | `generate`, `memberActivityRate`, `availabilityRate`, `fineCollectionRate`, `isHealthy`, `warnings`, `summary` | агрегирует `CollectionStatistics`, `CirculationStatistics`, использует подсистемы библиотеки |

### staff — сотрудники библиотеки

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `Librarian` | `staffId`, `name`, `contact`, `hireDate`, `active` | `roleName`, `contactLabel`, `deactivate`, `activate`, `isActive` | базовый класс сотрудников, содержит `PersonName`, `ContactInfo`, `LibraryDate` |
| `Cataloguer` | `cataloguedCount` | `addCatalogItem`, `removeCatalogItem`, `registerCopy`, `roleName` | наследует `Librarian`, использует `LibraryCatalog`, `InventoryRegistry` |
| `CirculationLibrarian` | `deskNumber`, `processedOperations` | `checkoutFor`, `acceptReturnFor`, `collectFine`, `roleName` | наследует `Librarian`, использует `CirculationDesk`, `FineLedger` |
| `ChiefLibrarian` | `department`, `approvedRequests` | `approveAcquisition`, `updateDepartment`, `reviewReport`, `roleName` | наследует `Librarian`, использует `AcquisitionsDesk`, `LibraryReport` |
| `StaffDirectory` | `librarians` | `hire`, `findById`, `findByRole`, `activeStaff`, `deactivate`, `totalStaff`, `clear` | агрегирует `Librarian` |

### service — фасад библиотеки

| Класс | Поля | Поведения | Связи |
|---|---|---|---|
| `Library` | `catalog`, `inventory`, `members`, `reservations`, `circulation`, `fines`, `fineSchedule`, `staff`, `notifications`, `reviews`, `acquisitions`, `events` | `addCatalogItem`, `addCopy`, `registerMember`, `suspendMember`, `reinstateMember`, `checkoutCopy`, `checkoutForReadingRoom`, `renewLoan`, `returnLoan`, `payFine`, `requestReservation`, `markReservationReady`, `cancelReservation`, `hireStaff`, `submitReview`, `requestAcquisition`, `notifyDueSoonLoans`, `notifyOverdueLoans`, `buildReport` | объединяет все подсистемы библиотеки и координирует сквозные сценарии |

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
| `InvalidCatalogItemException` | некорректные данные издания или каталога |
| `ItemNotFoundException` | издание не найдено в каталоге |
| `InvalidInventoryDataException` | некорректные данные экземпляра, полки, отчёта или реставрации |
| `InvalidCopyStateException` | недопустимое состояние экземпляра книги |
| `InventoryCapacityException` | превышена вместимость полки или зала |
| `InvalidMemberDataException` | некорректные данные читателя или библиотечной карты |
| `MemberNotFoundException` | читатель не найден |
| `ReservationException` | некорректное состояние или данные бронирования |
| `FineException` | некорректные данные или состояние штрафа либо платежа |
| `InsufficientPaymentException` | сумма или валюта платежа недостаточны для штрафа |
| `InvalidLoanStateException` | некорректные данные или недопустимое состояние выдачи |
| `LoanLimitExceededException` | превышен лимит активных выдач читателя |
| `LoanNotFoundException` | выдача не найдена |
| `ItemNotAvailableException` | экземпляр недоступен для выдачи |
| `MemberSuspendedException` | читатель заблокирован и не может получать выдачи |
| `NotificationException` | некорректные данные или состояние уведомления |
| `InvalidReviewException` | некорректные данные отзыва |
| `InvalidRatingException` | оценка вне допустимого диапазона 1..5 |
| `AcquisitionException` | некорректные данные или недопустимое состояние заявки на закупку |
| `InvalidEventException` | некорректные данные или отсутствие события |
| `InvalidReportException` | некорректные данные или несогласованные показатели отчёта |
| `InvalidStaffDataException` | некорректные данные сотрудника или недопустимое действие |
| `StaffNotFoundException` | сотрудник не найден |

## CI и релиз

Workflow `.github/workflows/ci3.yml` собирает `lab3`, запускает тесты, проверяет
покрытие строк не ниже 90% через `gcovr` и запускает `cppcheck`. Job `package`
собирает цель `library_cli` и упаковывает `library_cli-linux-x86_64.tar.gz`; на push
job `release` публикует архив в GitHub Releases с тегом `lab3-build-<номер запуска>`.
