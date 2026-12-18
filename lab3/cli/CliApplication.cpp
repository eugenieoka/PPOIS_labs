#include "CliApplication.h"

#include <cctype>
#include <memory>
#include <sstream>
#include <vector>

#include "library/Constants.h"
#include "library/Enums.h"
#include "library/catalog/Author.h"
#include "library/catalog/Book.h"
#include "library/catalog/Genre.h"
#include "library/catalog/Publisher.h"
#include "library/core/Address.h"
#include "library/core/ContactInfo.h"
#include "library/core/ISBN.h"
#include "library/core/Money.h"
#include "library/core/PersonName.h"
#include "library/exceptions/InvalidDateException.h"
#include "library/exceptions/LibraryException.h"
#include "library/members/AdultMember.h"
#include "library/members/ChildMember.h"
#include "library/members/LibraryCard.h"
#include "library/members/StudentMember.h"
#include "library/staff/Cataloguer.h"
#include "library/staff/ChiefLibrarian.h"
#include "library/staff/CirculationLibrarian.h"

namespace library::cli {
namespace {

std::string trim(const std::string& value) {
    std::size_t begin = 0;
    while (begin < value.size() && std::isspace(static_cast<unsigned char>(value[begin])) != 0) {
        ++begin;
    }
    std::size_t end = value.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(value[end - 1])) != 0) {
        --end;
    }
    return value.substr(begin, end - begin);
}

LibraryDate defaultDate() {
    return LibraryDate(15, 11, 2026);
}

} // namespace

CliApplication::CliApplication(std::istream& input, std::ostream& output)
    : input_(input), output_(output) {}

int CliApplication::run() {
    output_ << "========================================\n"
            << " Система управления библиотекой (Lab3)\n"
            << "========================================\n";
    while (!inputClosed_) {
        printMainMenu();
        try {
            const int choice = promptInt("Выбор", 0);
            switch (choice) {
                case 1:
                    runCatalogMenu();
                    break;
                case 2:
                    runInventoryMenu();
                    break;
                case 3:
                    runMembersMenu();
                    break;
                case 4:
                    runCirculationMenu();
                    break;
                case 5:
                    runFinesMenu();
                    break;
                case 6:
                    runReservationsMenu();
                    break;
                case 7:
                    runStaffMenu();
                    break;
                case 8:
                    runReviewsMenu();
                    break;
                case 9:
                    runAcquisitionsMenu();
                    break;
                case 10:
                    runNotificationsMenu();
                    break;
                case 11:
                    runAnalyticsMenu();
                    break;
                case 12:
                    try {
                        loadDemoData();
                    } catch (const std::exception& error) {
                        output_ << "Ошибка загрузки демо-данных: " << error.what() << '\n';
                    }
                    break;
                case 0:
                    output_ << "До свидания!\n";
                    return 0;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
    return 0;
}

void CliApplication::printMainMenu() const {
    output_ << "\nГлавное меню:\n"
            << "  1. Каталог изданий\n"
            << "  2. Книжный фонд\n"
            << "  3. Читатели\n"
            << "  4. Выдача и возврат\n"
            << "  5. Штрафы и платежи\n"
            << "  6. Бронирования\n"
            << "  7. Сотрудники\n"
            << "  8. Отзывы\n"
            << "  9. Закупки\n"
            << " 10. Уведомления\n"
            << " 11. Аналитика и отчёт\n"
            << " 12. Загрузить демо-данные\n"
            << "  0. Выход\n";
}

void CliApplication::runCatalogMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Каталог изданий ---\n"
                << "  1. Добавить книгу\n"
                << "  2. Показать каталог\n"
                << "  3. Найти по названию\n"
                << "  4. Удалить издание\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    addBook();
                    break;
                case 2:
                    showCatalog();
                    break;
                case 3:
                    searchCatalog();
                    break;
                case 4:
                    removeCatalogItem();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runInventoryMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Книжный фонд ---\n"
                << "  1. Добавить экземпляр\n"
                << "  2. Показать экземпляры\n"
                << "  3. Отправить экземпляр в ремонт\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    addCopy();
                    break;
                case 2:
                    showInventory();
                    break;
                case 3:
                    sendCopyToRepair();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runMembersMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Читатели ---\n"
                << "  1. Зарегистрировать читателя\n"
                << "  2. Показать читателей\n"
                << "  3. Заблокировать читателя\n"
                << "  4. Разблокировать читателя\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    registerMember();
                    break;
                case 2:
                    showMembers();
                    break;
                case 3:
                    suspendMember();
                    break;
                case 4:
                    reinstateMember();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runCirculationMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Выдача и возврат ---\n"
                << "  1. Выдать на дом\n"
                << "  2. Выдать в читальный зал\n"
                << "  3. Продлить выдачу\n"
                << "  4. Принять возврат\n"
                << "  5. Показать активные выдачи\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    checkoutHome();
                    break;
                case 2:
                    checkoutReadingRoom();
                    break;
                case 3:
                    renewLoan();
                    break;
                case 4:
                    returnLoan();
                    break;
                case 5:
                    showActiveLoans();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runFinesMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Штрафы и платежи ---\n"
                << "  1. Показать штрафы\n"
                << "  2. Оплатить штраф\n"
                << "  3. Показать платежи\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    showFines();
                    break;
                case 2:
                    payFine();
                    break;
                case 3:
                    showPayments();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runReservationsMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Бронирования ---\n"
                << "  1. Создать бронирование\n"
                << "  2. Отметить бронирование готовым\n"
                << "  3. Отменить бронирование\n"
                << "  4. Показать бронирования\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    createReservation();
                    break;
                case 2:
                    markReservationReady();
                    break;
                case 3:
                    cancelReservation();
                    break;
                case 4:
                    showReservations();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runStaffMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Сотрудники ---\n"
                << "  1. Нанять сотрудника\n"
                << "  2. Показать сотрудников\n"
                << "  3. Деактивировать сотрудника\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    hireStaff();
                    break;
                case 2:
                    showStaff();
                    break;
                case 3:
                    deactivateStaff();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runReviewsMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Отзывы ---\n"
                << "  1. Оставить отзыв\n"
                << "  2. Показать отзывы издания\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    submitReview();
                    break;
                case 2:
                    showReviewsForItem();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runAcquisitionsMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Закупки ---\n"
                << "  1. Создать заявку\n"
                << "  2. Показать заявки\n"
                << "  3. Утвердить заявку\n"
                << "  4. Отметить заявку заказанной\n"
                << "  5. Принять поставку\n"
                << "  6. Отклонить заявку\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    createAcquisition();
                    break;
                case 2:
                    showAcquisitions();
                    break;
                case 3:
                    approveAcquisition();
                    break;
                case 4:
                    markAcquisitionOrdered();
                    break;
                case 5:
                    receiveAcquisition();
                    break;
                case 6:
                    rejectAcquisition();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runNotificationsMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Уведомления ---\n"
                << "  1. Показать все уведомления\n"
                << "  2. Показать непрочитанные читателя\n"
                << "  3. Напомнить о скором возврате\n"
                << "  4. Уведомить о просроченных выдачах\n"
                << "  5. Отметить все уведомления читателя прочитанными\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    showNotifications();
                    break;
                case 2:
                    showUnreadNotifications();
                    break;
                case 3:
                    notifyDueSoonLoans();
                    break;
                case 4:
                    notifyOverdueLoans();
                    break;
                case 5:
                    markNotificationsRead();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::runAnalyticsMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Аналитика и отчёт ---\n"
                << "  1. Построить отчёт\n"
                << "  2. Показать журнал событий\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    buildReport();
                    break;
                case 2:
                    showEvents();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::addBook() {
    const int64_t itemId = promptInt64("ID издания", nextItemId());
    const std::string title = promptLine("Название", "Новая книга");
    const std::string authorFirst = promptLine("Имя автора", "Иван");
    const std::string authorLast = promptLine("Фамилия автора", "Петров");
    const std::string isbnValue = promptLine("ISBN", "9780306406157");
    const int year = promptInt("Год издания", 2026);
    const int pages = promptInt("Количество страниц", 100);
    const std::string publisherName = promptLine("Издательство", "Библиотека");
    const std::string genreCode = promptLine("Код жанра", "GEN");

    auto publisher = std::make_shared<Publisher>(
        1, publisherName, Address("Main street", "Moscow", "101000", "1"),
        ContactInfo("publisher@example.com", "+7-900-000-00-01"));
    auto book = std::make_shared<Book>(itemId, ISBN(isbnValue), title, publisher,
                                       Genre(genreCode, "General", "General literature"), year,
                                       "Russian", Money(500.0), pages, 1, "Hardcover");
    book->addAuthor(std::make_shared<Author>(1, PersonName(authorFirst, authorLast), "", "Russia"));
    library_.addCatalogItem(book);
    output_ << "Книга #" << itemId << " добавлена в каталог.\n";
}

void CliApplication::showCatalog() const {
    if (library_.catalog().items().empty()) {
        output_ << "Каталог пуст.\n";
        return;
    }
    for (const auto& item : library_.catalog().items()) {
        output_ << "  #" << item->itemId() << " [" << item->itemType() << "] " << item->title()
                << " (" << item->publicationYear() << ") - " << item->citation() << '\n';
    }
}

void CliApplication::searchCatalog() {
    const std::string query = promptLine("Часть названия", "");
    if (query.empty()) {
        throw LibraryException("Поисковый запрос не должен быть пустым");
    }
    const auto found = library_.catalog().findByTitle(query);
    if (found.empty()) {
        output_ << "Издания не найдены.\n";
        return;
    }
    for (const auto& item : found) {
        output_ << "  #" << item->itemId() << " " << item->title() << " - " << item->citation()
                << '\n';
    }
}

void CliApplication::removeCatalogItem() {
    const int64_t itemId = promptInt64("ID издания", 1);
    library_.catalog().removeItem(itemId);
    output_ << "Издание #" << itemId << " удалено.\n";
}

void CliApplication::addCopy() {
    const int64_t itemId = promptInt64("ID издания", 1);
    const int64_t copyId = promptInt64("ID экземпляра", nextCopyId());
    const std::string inventoryNumber = promptLine("Инвентарный номер",
                                                   "INV-" + std::to_string(copyId));
    const int conditionChoice = promptInt("Состояние (1-New, 2-Good, 3-Worn, 4-Damaged, 5-Lost)",
                                          2);
    CopyCondition condition = CopyCondition::Good;
    switch (conditionChoice) {
        case 1:
            condition = CopyCondition::New;
            break;
        case 2:
            condition = CopyCondition::Good;
            break;
        case 3:
            condition = CopyCondition::Worn;
            break;
        case 4:
            condition = CopyCondition::Damaged;
            break;
        case 5:
            condition = CopyCondition::Lost;
            break;
        default:
            throw LibraryException("Неизвестное состояние экземпляра");
    }
    const std::string shelfCode = promptLine("Код полки", "S-1");
    const LibraryDate acquiredOn = promptDate("Дата поступления", defaultDate());

    auto copy = std::make_shared<BookCopy>(copyId, library_.catalog().findById(itemId),
                                           inventoryNumber, condition, shelfCode, acquiredOn);
    library_.addCopy(copy);
    output_ << "Экземпляр #" << copyId << " добавлен в фонд.\n";
}

void CliApplication::showInventory() const {
    if (library_.inventory().copies().empty()) {
        output_ << "Книжный фонд пуст.\n";
        return;
    }
    for (const auto& copy : library_.inventory().copies()) {
        output_ << "  #" << copy->copyId() << " item=" << copy->item()->itemId()
                << " inv=" << copy->inventoryNumber() << " status="
                << toString(copy->status()) << " condition=" << copy->conditionLabel()
                << " shelf=" << copy->shelfCode() << '\n';
    }
}

void CliApplication::sendCopyToRepair() {
    const int64_t copyId = promptInt64("ID экземпляра", 1);
    const auto copy = library_.inventory().findCopy(copyId);
    copy->sendToRepair();
    output_ << "Экземпляр #" << copyId << " отправлен в ремонт.\n";
}

void CliApplication::registerMember() {
    const int64_t memberId = promptInt64("ID читателя", nextMemberId());
    const std::string firstName = promptLine("Имя", "Анна");
    const std::string lastName = promptLine("Фамилия", "Смирнова");
    const int typeChoice = promptInt("Тип (1-взрослый, 2-студент, 3-ребёнок)", 1);
    const std::string email = promptLine("Email", "member" + std::to_string(memberId) +
                                                      "@example.com");
    const std::string phone = promptLine("Телефон", "+7-900-000-00-02");
    const LibraryDate registeredOn = promptDate("Дата регистрации", defaultDate());

    LibraryCard card("CARD-" + std::to_string(memberId), memberId, LibraryDate(1, 1, 2025),
                     LibraryDate(1, 1, 2030));
    Address address("Main street", "Moscow", "101000", "1");
    ContactInfo contact(email, phone);
    PersonName name(firstName, lastName);

    std::shared_ptr<Member> member;
    switch (typeChoice) {
        case 1: {
            const std::string occupation = promptLine("Профессия", "Читатель");
            const std::string employer = promptLine("Место работы", "Не указано");
            member = std::make_shared<AdultMember>(memberId, card, name, address, contact,
                                                   registeredOn, occupation, employer);
            break;
        }
        case 2: {
            const std::string university = promptLine("Университет", "Университет");
            const std::string studentId = promptLine("Студенческий билет",
                                                     "ST-" + std::to_string(memberId));
            member = std::make_shared<StudentMember>(memberId, card, name, address, contact,
                                                     registeredOn, university, studentId, 0.25);
            break;
        }
        case 3: {
            const PersonName guardianName("Иван", "Смирнов");
            const ContactInfo guardianContact("guardian@example.com", "+7-900-000-00-03");
            member = std::make_shared<ChildMember>(memberId, card, name, address, contact,
                                                   registeredOn, guardianName, guardianContact);
            break;
        }
        default:
            throw LibraryException("Неизвестный тип читателя");
    }
    library_.registerMember(member);
    output_ << "Читатель #" << memberId << " зарегистрирован (" << member->membershipClass()
            << ").\n";
}

void CliApplication::showMembers() const {
    if (library_.members().members().empty()) {
        output_ << "Читатели не зарегистрированы.\n";
        return;
    }
    for (const auto& member : library_.members().members()) {
        output_ << "  #" << member->memberId() << " " << member->name().fullName() << " ["
                << member->membershipClass() << "] status=" << toString(member->status())
                << " card=" << member->card().cardNumber() << '\n';
    }
}

void CliApplication::suspendMember() {
    const int64_t memberId = promptInt64("ID читателя", 1);
    library_.suspendMember(memberId);
    output_ << "Читатель #" << memberId << " заблокирован.\n";
}

void CliApplication::reinstateMember() {
    const int64_t memberId = promptInt64("ID читателя", 1);
    library_.reinstateMember(memberId);
    output_ << "Читатель #" << memberId << " разблокирован.\n";
}

void CliApplication::checkoutHome() {
    const int64_t copyId = promptInt64("ID экземпляра", 1);
    const int64_t memberId = promptInt64("ID читателя", 1);
    const LibraryDate today = promptDate("Дата выдачи", defaultDate());
    const auto loan = library_.checkoutCopy(copyId, memberId, today);
    output_ << "Выдача #" << loan->loanId() << " (" << loan->loanType() << "), вернуть до "
            << loan->dueOn().toString() << ".\n";
}

void CliApplication::checkoutReadingRoom() {
    const int64_t copyId = promptInt64("ID экземпляра", 1);
    const int64_t memberId = promptInt64("ID читателя", 1);
    const LibraryDate today = promptDate("Дата выдачи", defaultDate());
    const std::string roomNumber = promptLine("Номер читального зала", "R-1");
    const auto loan = library_.checkoutForReadingRoom(copyId, memberId, today, roomNumber);
    output_ << "Выдача #" << loan->loanId() << " (" << loan->loanType() << "), вернуть до "
            << loan->dueOn().toString() << ".\n";
}

void CliApplication::renewLoan() {
    const int64_t loanId = promptInt64("ID выдачи", 1);
    const LibraryDate today = promptDate("Дата продления", defaultDate());
    const LibraryDate newDue = library_.renewLoan(loanId, today);
    output_ << "Выдача #" << loanId << " продлена до " << newDue.toString() << ".\n";
}

void CliApplication::returnLoan() {
    const int64_t loanId = promptInt64("ID выдачи", 1);
    const LibraryDate today = promptDate("Дата возврата", defaultDate());
    const auto fine = library_.returnLoan(loanId, today);
    if (!fine) {
        output_ << "Возврат принят, штраф не начислен.\n";
    } else {
        output_ << "Возврат принят, начислен штраф #" << fine->fineId() << ": "
                << fine->amount().format() << ".\n";
    }
}

void CliApplication::showActiveLoans() const {
    const auto active = library_.circulation().activeLoans();
    if (active.empty()) {
        output_ << "Активных выдач нет.\n";
        return;
    }
    for (const auto& loan : active) {
        output_ << "  #" << loan->loanId() << " copy=" << loan->copyId()
                << " member=" << loan->memberId() << " type=" << loan->loanType()
                << " due=" << loan->dueOn().toString() << " renewals=" << loan->renewals()
                << '\n';
    }
}

void CliApplication::showFines() const {
    if (library_.fines().fines().empty()) {
        output_ << "Штрафов нет.\n";
        return;
    }
    for (const auto& fine : library_.fines().fines()) {
        output_ << "  " << fine->summary() << " member=" << fine->memberId()
                << " loan=" << fine->loanId() << '\n';
    }
}

void CliApplication::payFine() {
    const int64_t fineId = promptInt64("ID штрафа", 1);
    const auto fine = library_.fines().findFine(fineId);
    const double amount = promptDouble("Сумма", fine->amount().amount());
    const int methodChoice = promptInt("Способ (1-Cash, 2-Card, 3-Online)", 2);
    PaymentMethod method = PaymentMethod::Card;
    switch (methodChoice) {
        case 1:
            method = PaymentMethod::Cash;
            break;
        case 2:
            method = PaymentMethod::Card;
            break;
        case 3:
            method = PaymentMethod::Online;
            break;
        default:
            throw LibraryException("Неизвестный способ оплаты");
    }
    const LibraryDate paidOn = promptDate("Дата оплаты", defaultDate());
    const auto payment = library_.payFine(fineId, Money(amount), method, paidOn);
    output_ << payment->summary() << ".\n";
}

void CliApplication::showPayments() const {
    if (library_.fines().payments().empty()) {
        output_ << "Платежей нет.\n";
        return;
    }
    for (const auto& payment : library_.fines().payments()) {
        output_ << "  " << payment->summary() << " fine=" << payment->fineId() << '\n';
    }
}

void CliApplication::createReservation() {
    const int64_t memberId = promptInt64("ID читателя", 1);
    const int64_t itemId = promptInt64("ID издания", 1);
    const LibraryDate createdAt = promptDate("Дата создания", defaultDate());
    const int holdDays = promptInt("Срок хранения (дней)", constants::kMaxReservationHoldDays);
    const auto reservation = library_.requestReservation(memberId, itemId, createdAt, holdDays);
    output_ << "Бронирование #" << reservation->reservationId() << " создано до "
            << reservation->expiresOn().toString() << ".\n";
}

void CliApplication::markReservationReady() {
    const int64_t reservationId = promptInt64("ID бронирования", 1);
    const LibraryDate today = promptDate("Дата", defaultDate());
    const auto reservation = library_.markReservationReady(reservationId, today);
    output_ << "Бронирование #" << reservation->reservationId()
            << " готово к выдаче.\n";
}

void CliApplication::cancelReservation() {
    const int64_t reservationId = promptInt64("ID бронирования", 1);
    library_.cancelReservation(reservationId);
    output_ << "Бронирование #" << reservationId << " отменено.\n";
}

void CliApplication::showReservations() const {
    if (library_.reservations().reservations().empty()) {
        output_ << "Бронирований нет.\n";
        return;
    }
    for (const auto& reservation : library_.reservations().reservations()) {
        output_ << "  #" << reservation->reservationId() << " member=" << reservation->memberId()
                << " item=" << reservation->itemId() << " status="
                << toString(reservation->status()) << " expires="
                << reservation->expiresOn().toString() << '\n';
    }
}

void CliApplication::hireStaff() {
    const int64_t staffId = promptInt64("ID сотрудника", nextStaffId());
    const std::string firstName = promptLine("Имя", "Анна");
    const std::string lastName = promptLine("Фамилия", "Смирнова");
    const std::string email = promptLine("Email",
                                         "staff" + std::to_string(staffId) + "@library.example");
    const LibraryDate hireDate = promptDate("Дата найма", defaultDate());
    const int roleChoice = promptInt("Роль (1-каталогизатор, 2-библиотекарь выдачи, "
                                     "3-главный библиотекарь)",
                                     1);
    const PersonName name(firstName, lastName);
    const ContactInfo contact(email, "+7-900-000-00-04");
    std::shared_ptr<Librarian> librarian;
    switch (roleChoice) {
        case 1:
            librarian = std::make_shared<Cataloguer>(staffId, name, contact, hireDate);
            break;
        case 2: {
            const std::string deskNumber = promptLine("Номер стойки", "D-1");
            librarian = std::make_shared<CirculationLibrarian>(staffId, name, contact, hireDate,
                                                               deskNumber);
            break;
        }
        case 3: {
            const std::string department = promptLine("Отдел", "Acquisitions");
            librarian = std::make_shared<ChiefLibrarian>(staffId, name, contact, hireDate,
                                                         department);
            break;
        }
        default:
            throw LibraryException("Неизвестная роль сотрудника");
    }
    library_.hireStaff(librarian);
    output_ << "Сотрудник #" << staffId << " нанят: " << librarian->roleName() << ".\n";
}

void CliApplication::showStaff() const {
    if (library_.staff().librarians().empty()) {
        output_ << "Сотрудников нет.\n";
        return;
    }
    for (const auto& librarian : library_.staff().librarians()) {
        output_ << "  #" << librarian->staffId() << " " << librarian->name().fullName() << " ["
                << librarian->roleName() << "] active=" << (librarian->isActive() ? "да" : "нет")
                << " contact=" << librarian->contactLabel() << '\n';
    }
}

void CliApplication::deactivateStaff() {
    const int64_t staffId = promptInt64("ID сотрудника", 1);
    library_.staff().deactivate(staffId);
    output_ << "Сотрудник #" << staffId << " деактивирован.\n";
}

void CliApplication::submitReview() {
    const int64_t memberId = promptInt64("ID читателя", 1);
    const int64_t itemId = promptInt64("ID издания", 1);
    const int rating = promptInt("Оценка (1..5)", 5);
    const std::string comment = promptLine("Комментарий", "Хорошая книга");
    const LibraryDate submittedOn = promptDate("Дата отзыва", defaultDate());
    const auto review = library_.submitReview(memberId, itemId, rating, comment, submittedOn);
    output_ << review->summary() << '\n';
}

void CliApplication::showReviewsForItem() {
    const int64_t itemId = promptInt64("ID издания", 1);
    const auto reviews = library_.reviews().reviewsForItem(itemId);
    if (reviews.empty()) {
        output_ << "Отзывов нет.\n";
        return;
    }
    output_ << "Средний рейтинг: " << library_.reviews().averageRatingFor(itemId) << '\n';
    for (const auto& review : reviews) {
        output_ << "  " << review->summary() << " (member=" << review->memberId() << ")\n";
    }
}

void CliApplication::createAcquisition() {
    const std::string title = promptLine("Название издания", "Новая книга");
    const std::string author = promptLine("Автор", "Автор");
    const std::string publisher = promptLine("Издательство", "Издательство");
    const int quantity = promptInt("Количество", 1);
    const double cost = promptDouble("Ориентировочная стоимость за единицу", 500.0);
    const int64_t requestedBy = promptInt64("ID сотрудника", 1);
    const LibraryDate requestedOn = promptDate("Дата заявки", defaultDate());
    const auto request = library_.requestAcquisition(title, author, publisher, quantity,
                                                      Money(cost), requestedBy, requestedOn);
    output_ << request->summary() << '\n';
}

void CliApplication::showAcquisitions() const {
    if (library_.acquisitions().requests().empty()) {
        output_ << "Заявок нет.\n";
        return;
    }
    for (const auto& request : library_.acquisitions().requests()) {
        output_ << "  " << request->summary() << " by staff=" << request->requestedBy() << '\n';
    }
}

void CliApplication::approveAcquisition() {
    const int64_t requestId = promptInt64("ID заявки", 1);
    const auto request = library_.acquisitions().approve(requestId);
    output_ << request->summary() << '\n';
}

void CliApplication::markAcquisitionOrdered() {
    const int64_t requestId = promptInt64("ID заявки", 1);
    const auto request = library_.acquisitions().markOrdered(requestId);
    output_ << request->summary() << '\n';
}

void CliApplication::receiveAcquisition() {
    const int64_t requestId = promptInt64("ID заявки", 1);
    const LibraryDate receivedOn = promptDate("Дата поступления", defaultDate());
    const auto request = library_.acquisitions().receive(requestId, receivedOn);
    output_ << request->summary() << '\n';
}

void CliApplication::rejectAcquisition() {
    const int64_t requestId = promptInt64("ID заявки", 1);
    const auto request = library_.acquisitions().reject(requestId);
    output_ << request->summary() << '\n';
}

void CliApplication::showNotifications() const {
    if (library_.notifications().notifications().empty()) {
        output_ << "Уведомлений нет.\n";
        return;
    }
    for (const auto& notification : library_.notifications().notifications()) {
        output_ << "  #" << notification->notificationId()
                << " member=" << notification->memberId() << " ["
                << toString(notification->type()) << "] " << notification->subject() << ": "
                << notification->preview()
                << (notification->isUnread() ? " (не прочитано)" : " (прочитано)") << '\n';
    }
}

void CliApplication::showUnreadNotifications() {
    const int64_t memberId = promptInt64("ID читателя", 1);
    const auto unread = library_.notifications().unreadFor(memberId);
    if (unread.empty()) {
        output_ << "Непрочитанных уведомлений нет.\n";
        return;
    }
    for (const auto& notification : unread) {
        output_ << "  #" << notification->notificationId() << " ["
                << toString(notification->type()) << "] " << notification->subject() << ": "
                << notification->preview() << '\n';
    }
}

void CliApplication::notifyDueSoonLoans() {
    const LibraryDate today = promptDate("Дата", defaultDate());
    const int daysBefore = promptInt("За сколько дней", 3);
    const int count = library_.notifyDueSoonLoans(today, daysBefore);
    output_ << "Создано уведомлений: " << count << ".\n";
}

void CliApplication::notifyOverdueLoans() {
    const LibraryDate today = promptDate("Дата", defaultDate());
    const int count = library_.notifyOverdueLoans(today);
    output_ << "Создано уведомлений: " << count << ".\n";
}

void CliApplication::markNotificationsRead() {
    const int64_t memberId = promptInt64("ID читателя", 1);
    const int count = library_.notifications().markAllRead(memberId);
    output_ << "Отмечено прочитанными: " << count << ".\n";
}

void CliApplication::buildReport() {
    const std::string title = promptLine("Название отчёта", "Отчёт библиотеки");
    const LibraryDate generatedOn = promptDate("Дата отчёта", defaultDate());
    const auto report = library_.buildReport(title, generatedOn);
    output_ << "\n" << report.summary() << '\n';
    const auto warnings = report.warnings();
    if (!warnings.empty()) {
        output_ << "Предупреждения:\n";
        for (const auto& warning : warnings) {
            output_ << "  - " << warning << '\n';
        }
    }
}

void CliApplication::showEvents() const {
    if (library_.events().events().empty()) {
        output_ << "Журнал событий пуст.\n";
        return;
    }
    output_ << "Всего событий: " << library_.events().totalEvents() << '\n';
    for (const auto& event : library_.events().events()) {
        output_ << "  " << event->summary() << '\n';
    }
}

void CliApplication::loadDemoData() {
    if (library_.catalog().totalItems() > 0 || library_.members().totalMembers() > 0 ||
        library_.inventory().totalCopies() > 0) {
        output_ << "Библиотека уже содержит данные; демо-данные не добавлены.\n";
        return;
    }
    const Address address("Main street", "Moscow", "101000", "1");
    auto publisher = std::make_shared<Publisher>(
        1, "Библиотека", address, ContactInfo("publisher@example.com", "+7-900-000-00-01"));
    const Genre genre("FIC", "Fiction", "General fiction");

    auto firstBook = std::make_shared<Book>(1, ISBN("9780306406157"), "Война и мир", publisher,
                                            genre, 1869, "Russian", Money(500.0), 1225, 1,
                                            "Hardcover");
    firstBook->addAuthor(
        std::make_shared<Author>(1, PersonName("Лев", "Толстой"), "", "Russia"));
    library_.addCatalogItem(firstBook);

    auto secondBook = std::make_shared<Book>(2, ISBN("0306406152"), "Одиссея", publisher, genre,
                                             1996, "Russian", Money(400.0), 560, 1, "Paperback");
    secondBook->addAuthor(
        std::make_shared<Author>(2, PersonName("Гомер", "Поэт"), "", "Greece"));
    library_.addCatalogItem(secondBook);

    library_.addCopy(std::make_shared<BookCopy>(1, firstBook, "INV-001", CopyCondition::Good,
                                                "S-1", LibraryDate(1, 11, 2026)));
    library_.addCopy(std::make_shared<BookCopy>(2, firstBook, "INV-002", CopyCondition::Good,
                                                "S-1", LibraryDate(1, 11, 2026)));
    library_.addCopy(std::make_shared<BookCopy>(3, secondBook, "INV-003", CopyCondition::Good,
                                                "S-2", LibraryDate(1, 11, 2026)));

    library_.registerMember(std::make_shared<AdultMember>(
        1, LibraryCard("CARD-1", 1, LibraryDate(1, 1, 2025), LibraryDate(1, 1, 2030)),
        PersonName("Анна", "Смирнова"), address,
        ContactInfo("anna@example.com", "+7-900-000-00-02"), LibraryDate(15, 11, 2026),
        "Инженер", "Acme"));
    library_.registerMember(std::make_shared<StudentMember>(
        2, LibraryCard("CARD-2", 2, LibraryDate(1, 1, 2025), LibraryDate(1, 1, 2030)),
        PersonName("Борис", "Иванов"), address,
        ContactInfo("boris@example.com", "+7-900-000-00-03"), LibraryDate(15, 11, 2026), "MSU",
        "S-002", 0.25));

    library_.hireStaff(std::make_shared<Cataloguer>(
        1, PersonName("Ольга", "Петрова"), ContactInfo("olga@library.example", "+7-900-000-00-04"),
        LibraryDate(1, 9, 2025)));
    library_.hireStaff(std::make_shared<CirculationLibrarian>(
        2, PersonName("Дмитрий", "Орлов"), ContactInfo("dmitry@library.example", "+7-900-000-00-05"),
        LibraryDate(1, 9, 2025), "D-1"));
    library_.hireStaff(std::make_shared<ChiefLibrarian>(
        3, PersonName("Елена", "Волкова"), ContactInfo("elena@library.example", "+7-900-000-00-06"),
        LibraryDate(1, 9, 2025), "Acquisitions"));

    static_cast<void>(library_.checkoutCopy(1, 1, LibraryDate(1, 11, 2026)));
    static_cast<void>(library_.submitReview(1, 1, 5, "Отличная книга", LibraryDate(10, 11, 2026)));
    static_cast<void>(library_.requestReservation(2, 2, LibraryDate(10, 11, 2026)));
    static_cast<void>(library_.requestAcquisition("Новая энциклопедия", "Редакция", "Наука", 2,
                                                  Money(750.0), 3, LibraryDate(10, 11, 2026)));
    output_ << "Демо-данные загружены.\n";
}

int64_t CliApplication::nextItemId() const {
    int64_t next = 1;
    for (const auto& item : library_.catalog().items()) {
        if (item->itemId() >= next) {
            next = item->itemId() + 1;
        }
    }
    return next;
}

int64_t CliApplication::nextCopyId() const {
    int64_t next = 1;
    for (const auto& copy : library_.inventory().copies()) {
        if (copy->copyId() >= next) {
            next = copy->copyId() + 1;
        }
    }
    return next;
}

int64_t CliApplication::nextMemberId() const {
    int64_t next = 1;
    for (const auto& member : library_.members().members()) {
        if (member->memberId() >= next) {
            next = member->memberId() + 1;
        }
    }
    return next;
}

int64_t CliApplication::nextStaffId() const {
    int64_t next = 1;
    for (const auto& librarian : library_.staff().librarians()) {
        if (librarian->staffId() >= next) {
            next = librarian->staffId() + 1;
        }
    }
    return next;
}

std::string CliApplication::promptLine(const std::string& label, const std::string& defaultValue) {
    output_ << label;
    if (!defaultValue.empty()) {
        output_ << " [" << defaultValue << "]";
    }
    output_ << ": " << std::flush;
    std::string line;
    if (!std::getline(input_, line)) {
        inputClosed_ = true;
        return defaultValue;
    }
    line = trim(line);
    return line.empty() ? defaultValue : line;
}

int CliApplication::promptInt(const std::string& label, int defaultValue) {
    const std::string text = promptLine(label, std::to_string(defaultValue));
    try {
        std::size_t consumed = 0;
        const int value = std::stoi(text, &consumed);
        if (consumed != text.size()) {
            throw LibraryException("Некорректное целое число: " + text);
        }
        return value;
    } catch (const LibraryException&) {
        throw;
    } catch (const std::exception&) {
        throw LibraryException("Некорректное целое число: " + text);
    }
}

int64_t CliApplication::promptInt64(const std::string& label, int64_t defaultValue) {
    const std::string text = promptLine(label, std::to_string(defaultValue));
    try {
        std::size_t consumed = 0;
        const int64_t value = std::stoll(text, &consumed);
        if (consumed != text.size()) {
            throw LibraryException("Некорректное целое число: " + text);
        }
        return value;
    } catch (const LibraryException&) {
        throw;
    } catch (const std::exception&) {
        throw LibraryException("Некорректное целое число: " + text);
    }
}

double CliApplication::promptDouble(const std::string& label, double defaultValue) {
    const std::string text = promptLine(label, std::to_string(defaultValue));
    try {
        std::size_t consumed = 0;
        const double value = std::stod(text, &consumed);
        if (consumed != text.size()) {
            throw LibraryException("Некорректное число: " + text);
        }
        return value;
    } catch (const LibraryException&) {
        throw;
    } catch (const std::exception&) {
        throw LibraryException("Некорректное число: " + text);
    }
}

LibraryDate CliApplication::promptDate(const std::string& label, const LibraryDate& defaultValue) {
    const std::string text = promptLine(label + " (dd.mm.yyyy)", defaultValue.toString());
    std::istringstream parser(text);
    int day = 0;
    int month = 0;
    int year = 0;
    char dotOne = ' ';
    char dotTwo = ' ';
    if (!(parser >> day >> dotOne >> month >> dotTwo >> year) || dotOne != '.' || dotTwo != '.') {
        throw InvalidDateException("Формат даты должен быть dd.mm.yyyy");
    }
    std::string extra;
    if (parser >> extra) {
        throw InvalidDateException("Формат даты должен быть dd.mm.yyyy");
    }
    return LibraryDate(day, month, year);
}

} // namespace library::cli
