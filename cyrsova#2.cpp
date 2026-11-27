//zavdannia 3
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <algorithm>
#include <iomanip>

using namespace std;

// Структура для дати
struct Date {
    int day;
    int month;
    int year;

    // Перевірка, чи належить дата певному періоду (спрощено для демонстрації)
    bool isToday() const {
        time_t t = time(0);
        tm* now = localtime(&t);
        return (day == now->tm_mday && month == (now->tm_mon + 1) && year == (now->tm_year + 1900));
    }

    bool isCurrentWeek() const {
        // Умовно вважаємо поточним тижнем той самий місяць і рік (або можна розширити логіку)
        time_t t = time(0);
        tm* now = localtime(&t);
        return (month == (now->tm_mon + 1) && year == (now->tm_year + 1900));
    }

    bool isCurrentMonth() const {
        time_t t = time(0);
        tm* now = localtime(&t);
        return (month == (now->tm_mon + 1) && year == (now->tm_year + 1900));
    }
};

// Клас Гаманець / Карта
class Wallet {
private:
    string name;
    double balance;
    bool isCredit;
public:
    Wallet(string n, double b, bool credit = false) : name(n), balance(b), isCredit(credit) {}

    string getName() const { return name; }
    double getBalance() const { return balance; }
    bool getIsCredit() const { return isCredit; }

    void deposit(double amount) {
        balance += amount;
    }

    void withdraw(double amount) {
        balance -= amount;
    }

    void display() const {
        cout << "- " << name << " (" << (isCredit ? "Кредитна" : "Дебетова")
            << ") | Баланс: " << fixed << setprecision(2) << balance << " грн\n";
    }
};

// Структура для транзакції (витрата / дохід)
struct Transaction {
    string walletName;
    string category;
    double amount;
    Date date;
    bool isIncome; // true - дохід, false - витрата
};

// Система управління фінансами
class FinanceManager {
private:
    vector<Wallet> wallets;
    vector<Transaction> transactions;

    Date getTodayDate() {
        time_t t = time(0);
        tm* now = localtime(&t);
        return { now->tm_mday, now->tm_mon + 1, now->tm_year + 1900 };
    }

public:
    void addWallet(const string& name, double initialBalance, bool isCredit) {
        wallets.push_back(Wallet(name, initialBalance, isCredit));
        cout << "Гаманець/карту успішно додано!\n";
    }

    void showWallets() const {
        cout << "\n=== ВАШІ ГАМАНЦІ ТА КАРТИ ===\n";
        if (wallets.empty()) {
            cout << "Немає створених гаманців.\n";
            return;
        }
        for (size_t i = 0; i < wallets.size(); ++i) {
            cout << i + 1 << ". ";
            wallets[i].display();
        }
    }

    void topUpWallet() {
        showWallets();
        if (wallets.empty()) return;

        int choice;
        double amount;
        cout << "Оберіть номер гаманця для поповнення: ";
        cin >> choice;
        if (choice < 1 || choice > wallets.size()) {
            cout << "Невірний вибір!\n";
            return;
        }

        cout << "Введіть суму поповнення: ";
        cin >> amount;
        if (amount <= 0) {
            cout << "Сума має бути більшою за нуль!\n";
            return;
        }

        wallets[choice - 1].deposit(amount);
        cout << "Гаманець успішно поповнено на " << amount << " грн!\n";
    }

    void addTransaction(bool isIncome) {
        showWallets();
        if (wallets.empty()) return;

        int choice;
        cout << "Оберіть номер гаманця: ";
        cin >> choice;
        if (choice < 1 || choice > wallets.size()) {
            cout << "Невірний вибір!\n";
            return;
        }

        double amount;
        cout << "Введіть суму: ";
        cin >> amount;
        if (amount <= 0) {
            cout << "Сума має бути більшою за нуль!\n";
            return;
        }

        // Перевірка балансу для витрат
        if (!isIncome && wallets[choice - 1].getBalance() < amount) {
            cout << "Попередження: недостатньо коштів на балансі (дозволено для кредитної карти).\n";
        }

        string category;
        cout << "Введіть категорію (напр. Їжа, Транспорт, Зарплата): ";
        cin >> category;

        Date today = getTodayDate();

        if (isIncome) {
            wallets[choice - 1].deposit(amount);
            transactions.push_back({ wallets[choice - 1].getName(), category, amount, today, true });
            cout << "Дохід успішно внесено!\n";
        }
        else {
            wallets[choice - 1].withdraw(amount);
            transactions.push_back({ wallets[choice - 1].getName(), category, amount, today, false });
            cout << "Витрату успішно внесено!\n";
        }
    }

    // Формування звіту та збереження у файл
    void generateReport(const string& periodName, int periodType) {
        ofstream file("financial_report.txt", ios::app);
        if (!file.is_open()) {
            cout << "Помилка відкриття файлу для збереження звіту!\n";
            return;
        }

        cout << "\n=== ЗВІТ ЗА ВИДАТКАМИ ТА КАТЕГОРІЯМИ (" << periodName << ") ===\n";
        file << "\n=== ЗВІТ ЗА ВИДАТКАМИ ТА КАТЕГОРІЯМИ (" << periodName << ") ===\n";

        double totalPeriodExpense = 0;

        for (const auto& t : transactions) {
            if (t.isIncome) continue; // цікавлять витрати

            bool match = false;
            if (periodType == 1 && t.date.isToday()) match = true;
            else if (periodType == 2 && t.date.isCurrentWeek()) match = true;
            else if (periodType == 3 && t.date.isCurrentMonth()) match = true;

            if (match) {
                string info = "Категорія: " + t.category + " | Сума: " + to_string(t.amount) + " грн | Гаманець: " + t.walletName;
                cout << info << "\n";
                file << info << "\n";
                totalPeriodExpense += t.amount;
            }
        }

        cout << "Загальна сума витрат за період: " << totalPeriodExpense << " грн\n";
        file << "Загальна сума витрат за період: " << totalPeriodExpense << " грн\n";
        file.close();
        cout << "Звіт успішно збережено у файл 'financial_report.txt'.\n";
    }

    // Формування рейтингів (ТОП-3 витрат і категорій)
    void generateRatings(int periodType) {
        vector<Transaction> filteredExpenses;
        for (const auto& t : transactions) {
            if (t.isIncome) continue;
            bool match = false;
            if (periodType == 2 && t.date.isCurrentWeek()) match = true;
            else if (periodType == 3 && t.date.isCurrentMonth()) match = true;

            if (match) filteredExpenses.push_back(t);
        }

        // Сортування витрат за сумою (спадання)
        sort(filteredExpenses.begin(), filteredExpenses.end(), [](const Transaction& a, const Transaction& b) {
            return a.amount > b.amount;
            });

        cout << "\n=== ТОП-3 ВИТРАТ ===\n";
        for (size_t i = 0; i < min((size_t)3, filteredExpenses.size()); ++i) {
            cout << i + 1 << ". Категорія: " << filteredExpenses[i].category
                << " — " << filteredExpenses[i].amount << " грн (" << filteredExpenses[i].walletName << ")\n";
        }

        // Групування за категоріями для ТОП-3 категорій
        vector<pair<string, double>> categorySums;
        for (const auto& t : filteredExpenses) {
            bool found = false;
            for (auto& cs : categorySums) {
                if (cs.first == t.category) {
                    cs.second += t.amount;
                    found = true;
                    break;
                }
            }
            if (!found) {
                categorySums.push_back({ t.category, t.amount });
            }
        }

        sort(categorySums.begin(), categorySums.end(), [](const pair<string, double>& a, const pair<string, double>& b) {
            return a.second > b.second;
            });

        cout << "\n=== ТОП-3 КАТЕГОРІЙ ВИДАТКІВ ===\n";
        for (size_t i = 0; i < min((size_t)3, categorySums.size()); ++i) {
            cout << i + 1 << ". " << categorySums[i].first << " — " << categorySums[i].second << " грн\n";
        }

        // Збереження рейтингів у файл
        ofstream file("ratings_report.txt", ios::app);
        if (file.is_open()) {
            file << "=== РЕЙТИНГИ (" << (periodType == 2 ? "Тиждень" : "Місяць") << ") ===\n";
            file.close();
            cout << "Рейтинги збережено у файл 'ratings_report.txt'.\n";
        }
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");
    FinanceManager manager;
    int choice;

    do {
        cout << "\n=== СИСТЕМА УПРАВЛІННЯ ПЕРСОНАЛЬНИМИ ФІНАНСАМИ ===\n";
        cout << "1. Додати гаманець/карту\n";
        cout << "2. Подивитися гаманці\n";
        cout << "3. Поповнити гаманець\n";
        cout << "4. Внести прибуток\n";
        cout << "5. Внести витрату\n";
        cout << "6. Сформувати звіт (день/тиждень/місяць)\n";
        cout << "7. Сформувати рейтинги (ТОП-3 тиждень/місяць)\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string name;
            double balance;
            int type;
            cout << "Введіть назву гаманця/карти: ";
            cin >> name;
            cout << "Початковий баланс: ";
            cin >> balance;
            cout << "Тип (1 - Дебетова, 2 - Кредитна): ";
            cin >> type;
            manager.addWallet(name, balance, type == 2);
            break;
        }
        case 2:
            manager.showWallets();
            break;
        case 3:
            manager.topUpWallet();
            break;
        case 4:
            manager.addTransaction(true);
            break;
        case 5:
            manager.addTransaction(false);
            break;
        case 6: {
            int period;
            cout << "Оберіть період звіту (1 - День, 2 - Тиждень, 3 - Місяць): ";
            cin >> period;
            if (period == 1) manager.generateReport("День", 1);
            else if (period == 2) manager.generateReport("Тиждень", 2);
            else if (period == 3) manager.generateReport("Місяць", 3);
            break;
        }
        case 7: {
            int period;
            cout << "Оберіть період рейтингу (2 - Тиждень, 3 - Місяць): ";
            cin >> period;
            if (period == 2 || period == 3) manager.generateRatings(period);
            break;
        }
        case 0:
            cout << "Вихід з програми...\n";
            break;
        default:
            cout << "Невірний вибір!\n";
        }
    } while (choice != 0);

    return 0;
}
//zavdannia 4
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

// Проста функція шифрування/розшифрування (зсув Цезаря на 3)
string encryptDecrypt(string text) {
    string result = text;
    for (size_t i = 0; i < text.size(); ++i) {
        result[i] = text[i] + 3;
    }
    return result;
}

// Створення зашифрованого файлу зі словами (якщо він не існує)
void createWordsFile() {
    ofstream file("words.txt");
    if (file.is_open()) {
        vector<string> words = { "програмування", "комп'ютер", "алгоритм", "змінна", "функція", "клас", "об'єкт" };
        for (const auto& w : words) {
            file << encryptDecrypt(w) << "\n";
        }
        file.close();
    }
}

// Завантаження слів із файлу та їх розшифрування
vector<string> loadWords() {
    createWordsFile(); // гарантуємо наявність файлу
    ifstream file("words.txt");
    vector<string> words;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            words.push_back(encryptDecrypt(line)); // розшифрування назад
        }
    }
    file.close();
    return words;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    srand(static_cast<unsigned int>(time(0)));

    vector<string> words = loadWords();
    if (words.empty()) {
        cout << "Помилка завантаження слів!\n";
        return 0;
    }

    // Вибір випадкового слова
    string secretWord = words[rand() % words.size()];
    string guessedState(secretWord.length(), '_');

    int maxAttempts = 6;
    int attempts = 0;
    string playerLetters = "";

    cout << "=== ГРА «ШИБЕНИЦЯ» ===\n";
    auto start_time = chrono::steady_clock::now();

    while (attempts < maxAttempts && guessedState != secretWord) {
        cout << "\nСлово: " << guessedState << "\n";
        cout << "Використані літери: " << playerLetters << "\n";
        cout << "Залишилось спроб: " << maxAttempts - attempts << "\n";
        cout << "Введіть літеру: ";

        char guess;
        cin >> guess;

        // Перевірка, чи не вводили вже цю літеру
        if (playerLetters.find(guess) != string::npos) {
            cout << "Ви вже вводили цю літеру!\n";
            continue;
        }

        playerLetters += guess;
        playerLetters += " ";

        bool found = false;
        for (size_t i = 0; i < secretWord.length(); ++i) {
            if (secretWord[i] == guess) {
                guessedState[i] = guess;
                found = true;
            }
        }

        if (!found) {
            attempts++;
            cout << "Такої літери немає у слові!\n";
        }
        else {
            cout << "Чудово! Літера є у слові.\n";
        }
    }

    auto end_time = chrono::steady_clock::now();
    auto elapsed_seconds = chrono::duration_cast<chrono::seconds>(end_time - start_time).count();

    bool won = (guessedState == secretWord);
    if (won) {
        cout << "\n ВІТАЄМО! Ви вгадали слово: " << secretWord << "\n";
    }
    else {
        cout << "\n НА ЖАЛЬ, ви програли. Шукане слово було: " << secretWord << "\n";
    }

    // Виведення статистики на екран
    cout << "\n=== СТАТИСТИКА ГРИ ===\n";
    cout << "Час гри: " << elapsed_seconds << " секунд\n";
    cout << "Кількість витрачених спроб: " << attempts << "\n";
    cout << "Шукане слово: " << secretWord << "\n";
    cout << "Літери гравця: " << playerLetters << "\n";

    // Збереження статистики у файл
    ofstream statFile("game_statistics.txt", ios::app);
    if (statFile.is_open()) {
        statFile << "--- Результат гри ---\n";
        statFile << "Статус: " << (won ? "Перемога" : "Поразка") << "\n";
        statFile << "Час: " << elapsed_seconds << " сек\n";
        statFile << "Спроб: " << attempts << "\n";
        statFile << "Слово: " << secretWord << "\n";
        statFile << "Літери: " << playerLetters << "\n\n";
        statFile.close();
        cout << "Статистику успішно збережено у файл 'game_statistics.txt'.\n";
    }

    return 0;
}