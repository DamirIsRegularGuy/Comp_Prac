// Обработка текстов: три задачи, меню ввода и тестирование.
//   1. Пары соседних слов (500 самых частых)
//   2. Биграммы букв (100 самых частых)
//   3. Шифр Виженера (шифрование и дешифровка)
// Файлы utf8.h и utf8.cpp остаются без изменений.
//
// Сборка: g++ -std=c++17 main.cpp utf8.cpp -o tasks

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include "utf8.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

typedef int unicodeChar;
typedef basic_string<unicodeChar> unicodeString;
typedef pair<unicodeString, unicodeString> wordPair;
typedef pair<int, int> bigram;
typedef pair<wordPair, int> countedWordPair;
typedef pair<bigram, int> countedBigram;

const size_t MAX_PAIRS_TO_PRINT = 500;
const size_t MAX_BIGRAMS_TO_PRINT = 100;
const int ALPHABET_SIZE = NUM_RUSSIAN_UPPER_LETTERS;    // 33 буквы

// ===================================================================
// Общие функции
// ===================================================================

// Слово (последовательность кодов Unicode) -> строка в UTF-8
string toUtf8(const unicodeString& s) {
    ostringstream out;
    for (size_t i = 0; i < s.length(); ++i)
        output_utf8(out, s[i]);
    return out.str();
}

// Сравнение слов по русскому алфавиту (буква Ё стоит после Е).
// Результат как у strcmp: <0, 0, >0.
int compareWords(const unicodeString& a, const unicodeString& b) {
    size_t n = min(a.length(), b.length());
    for (size_t i = 0; i < n; ++i) {
        int c = compareRussianLetters(a[i], b[i]);
        if (c != 0)
            return c;
    }
    if (a.length() < b.length()) return -1;
    if (a.length() > b.length()) return 1;
    return 0;
}

// Читает UTF-8 текст: каждая русская буква переводится в строчную
// и заменяется своим номером в алфавите (0..32). Всё остальное
// (пробелы, переводы строк, знаки, цифры, латиница) отбрасывается.
vector<int> readLetterNumbers(istream& in) {
    vector<int> result;
    while (true) {
        bool readFails = false;
        int c = get_utf8_code_point(in, readFails);
        if (readFails)
            break;
        if (isRussianLetter(c))
            result.push_back(russianLetterOrder_NoCase(c));
    }
    return result;
}

// ===================================================================
// Задача 1. Пары соседних слов
// ===================================================================

static int comparePairsOfWords(const wordPair& x, const wordPair& y) {
    int c = compareWords(x.first, y.first);
    if (c != 0)
        return c;
    return compareWords(x.second, y.second);
}

struct WordPairLess {
    bool operator()(const wordPair& x, const wordPair& y) const {
        return comparePairsOfWords(x, y) < 0;
    }
};

// Между словами пары допустимы только пробелы, переводы строк и дефисы
static bool isSeparator(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '-';
}

// Сначала чаще встречающиеся пары, при равенстве - лексикографически
static bool compareCountedPairs(
    const countedWordPair& x, const countedWordPair& y
) {
    if (x.second != y.second)
        return x.second > y.second;
    return comparePairsOfWords(x.first, y.first) < 0;
}

// Возвращает ВСЕ пары, упорядоченные по условию задачи
vector<countedWordPair> sortedWordPairs(istream& in) {
    map<wordPair, int, WordPairLess> pairs;
    unicodeString word, prev;
    bool inWord = false;    // идёт чтение букв слова
    bool havePrev = false;  // между prev и текущей позицией только разделители

    auto finishWord = [&]() {
        if (havePrev)
            ++pairs[wordPair(prev, word)];
        prev = word;
        havePrev = true;
    };

    while (true) {
        bool readFails = false;
        int c = get_utf8_code_point(in, readFails);
        if (readFails)
            break;
        if (isRussianLetter(c)) {
            if (!inWord) {
                word.clear();
                inWord = true;
            }
            word += unicodeChar(toLowerLetter(c));
        } else {
            if (inWord) {
                finishWord();
                inWord = false;
            }
            if (!isSeparator(c))
                havePrev = false;   // знак препинания и т.п. разрывает цепочку
        }
    }
    if (inWord)
        finishWord();

    vector<countedWordPair> result(pairs.begin(), pairs.end());
    sort(result.begin(), result.end(), compareCountedPairs);
    return result;
}

string formatWordPairs(const vector<countedWordPair>& v, size_t limit) {
    ostringstream out;
    size_t n = min(v.size(), limit);
    for (size_t i = 0; i < n; ++i) {
        out << v[i].second << '\t' << toUtf8(v[i].first.first) << ' '
            << toUtf8(v[i].first.second) << '\n';
    }
    out << "Всего различных пар: " << v.size() << '\n';
    return out.str();
}

string task1(const string& text) {
    istringstream in(text);
    return formatWordPairs(sortedWordPairs(in), MAX_PAIRS_TO_PRINT);
}

// ===================================================================
// Задача 2. Биграммы (пары соседних букв внутри слова)
// ===================================================================

static int compareBigrams(const bigram& x, const bigram& y) {
    int c = compareRussianLetters(x.first, y.first);
    if (c != 0)
        return c;
    return compareRussianLetters(x.second, y.second);
}

struct BigramLess {
    bool operator()(const bigram& x, const bigram& y) const {
        return compareBigrams(x, y) < 0;
    }
};

static bool compareCountedBigrams(
    const countedBigram& x, const countedBigram& y
) {
    if (x.second != y.second)
        return x.second > y.second;
    return compareBigrams(x.first, y.first) < 0;
}

// Возвращает ВСЕ биграммы по убыванию частоты; total - общее число биграмм
vector<countedBigram> sortedBigrams(istream& in, long long& total) {
    map<bigram, int, BigramLess> counts;
    total = 0;
    int prev = 0;
    bool havePrev = false;      // предыдущий символ был буквой

    while (true) {
        bool readFails = false;
        int c = get_utf8_code_point(in, readFails);
        if (readFails)
            break;
        if (isRussianLetter(c)) {
            c = toLowerLetter(c);
            if (havePrev) {
                ++counts[bigram(prev, c)];
                ++total;
            }
            prev = c;
            havePrev = true;
        } else {
            havePrev = false;   // любой не-буквенный символ заканчивает слово
        }
    }
    vector<countedBigram> result(counts.begin(), counts.end());
    sort(result.begin(), result.end(), compareCountedBigrams);
    return result;
}

string formatBigrams(
    const vector<countedBigram>& v, long long total, size_t limit
) {
    ostringstream out;
    size_t n = min(v.size(), limit);
    for (size_t i = 0; i < n; ++i) {
        out << v[i].second << '\t';
        output_utf8(out, v[i].first.first);
        output_utf8(out, v[i].first.second);
        out << '\n';
    }
    out << "Всего биграмм: " << total << '\n';
    out << "Различных биграмм: " << v.size() << '\n';
    return out.str();
}

string task2(const string& text) {
    istringstream in(text);
    long long total = 0;
    vector<countedBigram> v = sortedBigrams(in, total);
    return formatBigrams(v, total, MAX_BIGRAMS_TO_PRINT);
}

// ===================================================================
// Задача 3. Шифр Виженера
// ===================================================================

// Ключевая фраза -> номера букв (строчные, всё лишнее отброшено)
vector<int> keyFromString(const string& phrase) {
    istringstream in(phrase);
    return readLetterNumbers(in);
}

// direction = +1 - шифрование, -1 - дешифровка.
// Результат: только русские строчные буквы без пробелов и переводов строк.
string vigenere(const string& text, const vector<int>& key, int direction) {
    istringstream in(text);
    vector<int> letters = readLetterNumbers(in);
    ostringstream out;
    for (size_t i = 0; i < letters.size(); ++i) {
        int k = key[i % key.size()];
        int c = ((letters[i] + direction * k) % ALPHABET_SIZE
                 + ALPHABET_SIZE) % ALPHABET_SIZE;
        output_utf8(out, lowerRussianLetter(c));
    }
    return out.str();
}

// ===================================================================
// Тестирование
// ===================================================================

static int testsRun = 0, testsPassed = 0;

// Печатает значение (возможно многострочное) с отступом
static void showValue(const string& label, const string& value) {
    cout << "    " << label << "\n";
    if (value.empty()) {
        cout << "        <пусто>\n";
        return;
    }
    istringstream in(value);
    string line;
    while (getline(in, line))
        cout << "        " << line << "\n";
}

// Один тест: показывает входные данные и полученный результат,
// а при несовпадении ещё и ожидаемый результат.
static void check(const string& name, const string& input,
                  const string& actual, const string& expected) {
    ++testsRun;
    bool ok = (actual == expected);
    if (ok)
        ++testsPassed;
    cout << "\nТест " << testsRun << ": " << name << "\n";
    showValue("Вход:", input);
    showValue("Результат:", actual);
    if (!ok)
        showValue("Ожидалось:", expected);
    cout << "    => " << (ok ? "[OK]" : "[FAIL]") << endl;
}

// Тест шифра Виженера: показывает ключ, режим и текст
static void checkVigenere(const string& name, const string& keyStr,
                          const string& text, int direction,
                          const string& expected) {
    string input = string(direction > 0 ? "Шифрование" : "Дешифровка")
                 + ", ключ: " + keyStr + "\nТекст: " + text;
    check(name, input,
          vigenere(text, keyFromString(keyStr), direction), expected);
}

void runTests() {
    testsRun = testsPassed = 0;
    cout << "=== Задача 1: пары слов ===" << endl;
    {
        string t = "Мама мыла раму. Мама мыла раму, а папа - читал\n"
                   "газету. Ёлка и ель; ёлка и ель 2 ёлка и ель.\n"
                   "Мама мыла\nраму — мама мыла раму.\n";
        check("частоты; дефис и перенос строки не разрывают пару, "
              "знаки препинания разрывают", t, task1(t),
              "4\tмама мыла\n4\tмыла раму\n3\tёлка и\n3\tи ель\n"
              "1\tа папа\n1\tпапа читал\n1\tчитал газету\n"
              "Всего различных пар: 7\n");
    }
    check("порядок при равных частотах: Ё после Е",
        "ель ёлка. ёлка ель.", task1("ель ёлка. ёлка ель."),
        "1\tель ёлка\n1\tёлка ель\nВсего различных пар: 2\n");
    check("нет пар: запятая между словами",
        "один, два", task1("один, два"), "Всего различных пар: 0\n");
    check("латиница и цифры разрывают пару",
        "один two два 3 три", task1("один two два 3 три"),
        "Всего различных пар: 0\n");
    check("регистр не важен",
        "Дом дом ДОМ", task1("Дом дом ДОМ"),
        "2\tдом дом\nВсего различных пар: 1\n");
    check("пустой текст", "", task1(""), "Всего различных пар: 0\n");

    cout << "\n=== Задача 2: биграммы ===" << endl;
    check("мама: ма x2, ам x1", "мама", task2("мама"),
        "2\tма\n1\tам\nВсего биграмм: 3\nРазличных биграмм: 2\n");
    check("дефис разрывает слово", "Ма-ма", task2("Ма-ма"),
        "2\tма\nВсего биграмм: 2\nРазличных биграмм: 1\n");
    check("буква ё", "ёе", task2("ёе"),
        "1\tёе\nВсего биграмм: 1\nРазличных биграмм: 1\n");
    check("односимвольные слова биграмм не дают", "а б в", task2("а б в"),
        "Всего биграмм: 0\nРазличных биграмм: 0\n");
    {
        // Текст из всех 33*33 двухбуквенных слов: каждая биграмма по разу
        string text;
        for (int i = 0; i < ALPHABET_SIZE; ++i)
            for (int j = 0; j < ALPHABET_SIZE; ++j) {
                ostringstream w;
                output_utf8(w, lowerRussianLetter(i));
                output_utf8(w, lowerRussianLetter(j));
                text += w.str() + " ";
            }
        string res = task2(text);
        int lines = count(res.begin(), res.end(), '\n');
        check("печатается не более 100 биграмм (+2 итоговые строки)",
              "1089 двухбуквенных слов (все сочетания букв алфавита)",
              "число строк вывода: " + to_string(lines),
              "число строк вывода: 102");
    }

    cout << "\n=== Задача 3: шифр Виженера ===" << endl;
    string plain = "Съешь же ещё этих мягких французских булок, "
                   "да выпей чаю!\n";
    string plainClean = "съешьжеещёэтихмягкихфранцузскихбулокдавыпейчаю";
    string cipher = "чбнгвннпямёэоьхйиссаъчишьърьрпюлщтчхйжкёхлтвёе";

    checkVigenere("а б, ключ б -> бв", "Б", "а б", +1, "бв");
    checkVigenere("шифрование фразы ключом «Ёжик»", "Ёжик", plain, +1,
                  cipher);
    checkVigenere("дешифровка возвращает буквы исходного текста",
                  "Ёжик", cipher, -1, plainClean);
    checkVigenere("ключ: прописные = строчные", "ЁЖИК", plain, +1, cipher);
    checkVigenere("ключ: лишние символы игнорируются",
                  "Ё-ж, и 1 к!", plain, +1, cipher);
    checkVigenere("не русские символы исключаются из шифртекста",
                  "а", "Hello, МИР! 123", +1, "мир");
    checkVigenere("перенос по кругу при шифровании (я + б = а)",
                  "б", "я", +1, "а");
    checkVigenere("перенос по кругу при дешифровке (а - б = я)",
                  "б", "а", -1, "я");
    {
        string key = "Длинная ключевая фраза";
        string enc = vigenere(plain, keyFromString(key), +1);
        check("шифрование, затем дешифровка длинным ключом дают исходные "
              "буквы",
              "Ключ: " + key + "\nТекст: " + plain,
              "шифртекст: " + enc + "\nпосле дешифровки: "
                  + vigenere(enc, keyFromString(key), -1),
              "шифртекст: " + enc + "\nпосле дешифровки: " + plainClean);
    }

    cout << "\nПройдено тестов: " << testsPassed << " из " << testsRun
         << endl;
}

// ===================================================================
// Меню и ввод данных
// ===================================================================

// Убирает пробелы по краям и кавычки (бывают при перетаскивании файла)
static string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos)
        return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    string r = s.substr(b, e - b + 1);
    if (r.size() >= 2 && r.front() == '"' && r.back() == '"')
        r = r.substr(1, r.size() - 2);
    return r;
}

static bool readLine(string& line) {
    if (!getline(cin, line))
        return false;
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
    return true;
}

static bool readFile(const string& name, string& text) {
    ifstream f(name, ios::binary);
    if (!f.is_open())
        return false;
    ostringstream ss;
    ss << f.rdbuf();
    text = ss.str();
    return true;
}

// Запрашивает текст: из файла или с клавиатуры
static bool askText(string& text) {
    cout << "Имя файла с текстом (Enter - ввести текст с клавиатуры): ";
    string line;
    if (!readLine(line))
        return false;
    string name = trim(line);
    if (name.empty()) {
        cout << "Вводите текст. Для окончания введите строку END" << endl;
        text.clear();
        while (readLine(line)) {
            if (line == "END")
                break;
            text += line;
            text += '\n';
        }
        return true;
    }
    if (!readFile(name, text)) {
        cout << "Не удалось открыть файл: " << name << endl;
        return false;
    }
    return true;
}

// Запрашивает ключ: фраза или имя файла с ключом
static bool askKey(vector<int>& key) {
    cout << "Ключевая фраза или имя файла с ключом: ";
    string line;
    if (!readLine(line))
        return false;
    string s = trim(line);
    string fromFile;
    if (readFile(s, fromFile))
        key = keyFromString(fromFile);
    else
        key = keyFromString(s);
    if (key.empty()) {
        cout << "В ключе нет русских букв." << endl;
        return false;
    }
    return true;
}

// Выводит результат на экран или в файл
static void emit(const string& result) {
    cout << "Файл для результата (Enter - вывести на экран): ";
    string line;
    readLine(line);
    string name = trim(line);
    if (name.empty()) {
        cout << "\n" << result << endl;
        return;
    }
    ofstream f(name, ios::binary);
    if (!f.is_open()) {
        cout << "Не удалось создать файл, вывожу на экран:\n" << result
             << endl;
        return;
    }
    f << result;
    cout << "Результат записан в файл " << name << endl;
}

static void printMenu() {
    cout << "\n==== Обработка текстов ====\n"
         << "1. Пары соседних слов (500 самых частых)\n"
         << "2. Биграммы (100 самых частых)\n"
         << "3. Шифр Виженера: зашифровать\n"
         << "4. Шифр Виженера: расшифровать\n"
         << "5. Запустить тесты\n"
         << "0. Выход\n"
         << "Ваш выбор: ";
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    while (true) {
        printMenu();
        string choice;
        if (!readLine(choice))
            break;
        choice = trim(choice);

        if (choice == "0") {
            break;
        } else if (choice == "1" || choice == "2") {
            string text;
            if (!askText(text))
                continue;
            emit(choice == "1" ? task1(text) : task2(text));
        } else if (choice == "3" || choice == "4") {
            vector<int> key;
            string text;
            if (!askKey(key) || !askText(text))
                continue;
            emit(vigenere(text, key, choice == "3" ? +1 : -1) + "\n");
        } else if (choice == "5") {
            runTests();
        } else {
            cout << "Неверный выбор, введите число от 0 до 5." << endl;
        }
    }
    return 0;
}