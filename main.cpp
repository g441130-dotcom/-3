#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace std;

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isGood(char c) {
    return isDigit(c) || isLetter(c);
}

char toLow(char c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

char toUp(char c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    return c;
}

string lowerStr(string s) {
    string r = "";
    for (int i = 0; i < (int)s.length(); i++) r += toLow(s[i]);
    return r;
}

string fixWord(string w) {
    string r = "";
    for (int i = 0; i < (int)w.length(); i++) {
        if (i == 0) r += toUp(w[i]);
        else r += toLow(w[i]);
    }
    return r;
}

bool hasChar(string s, char c) {
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] == c) return true;
    return false;
}

bool hasDigit(string w) {
    for (int i = 0; i < (int)w.length(); i++)
        if (isDigit(w[i])) return true;
    return false;
}

bool hasLetter(string w) {
    for (int i = 0; i < (int)w.length(); i++)
        if (isLetter(w[i])) return true;
    return false;
}

bool hasSame(string w) {
    for (int i = 0; i < (int)w.length(); i++)
        for (int j = i + 1; j < (int)w.length(); j++)
            if (isLetter(w[i]) && w[i] == w[j]) return true;
    return false;
}

bool firstAgain(string w) {
    if (w.length() == 0 || !isLetter(w[0])) return false;
    for (int i = 1; i < (int)w.length(); i++)
        if (w[i] == w[0]) return true;
    return false;
}

int cmp(string a, string b) {
    int i = 0;
    while (i < (int)a.length() && i < (int)b.length()) {
        if (a[i] != b[i]) return a[i] - b[i];
        i++;
    }
    return (int)a.length() - (int)b.length();
}

vector<string> sortWords(vector<string> v) {
    for (int i = 1; i < (int)v.size(); i++) {
        string x = v[i];
        int j = i - 1;
        while (j >= 0 && cmp(v[j], x) > 0) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = x;
    }
    return v;
}

void readWords(string s, vector<string>& words, vector<string>& marks) {
    string word = "";
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (isGood(c)) {
            word += c;
        } else {
            if (word != "") {
                words.push_back(word);
                marks.push_back("");
                word = "";
            }
            if (c != ' ' && c != '\t' && !words.empty()) marks.back() += c;
        }
    }
    if (word != "") {
        words.push_back(word);
        marks.push_back("");
    }
}

string editText(vector<string>& words, vector<string>& marks) {
    string res = "";
    int n = (int)words.size();
    for (int i = 0; i < n; i++) {
        res += fixWord(words[i]);
        string m = marks[i];
        if (m != "..." && m.length() > 1) m = string(1, m[0]);
        if (i == n - 1) {
            if (m != "...") m = ".";
            res += m;
        } else {
            res += m + " ";
        }
    }
    return res;
}

void printList(string title, vector<string>& v) {
    cout << title << ": ";
    if (v.empty()) cout << "-";
    for (int i = 0; i < (int)v.size(); i++) cout << v[i] << " ";
    cout << endl;
}

void task3(vector<string>& words) {
    cout << "\n--- Выборка слов ---\n";
    vector<string> a, b, c, d, e, f;
    for (int i = (int)words.size() - 1; i >= 0; i--) a.push_back(words[i]);
    b = sortWords(words);
    for (int i = 0; i < (int)words.size(); i++) {
        string w = words[i];
        if (!hasDigit(w)) c.push_back(w);
        if (hasSame(w)) d.push_back(w);
        if (firstAgain(w)) e.push_back(w);
    }
    for (int i = 0; i < (int)words.size(); i++)
        if (hasLetter(words[i]) && !hasDigit(words[i])) f.push_back(words[i]);
    for (int i = 0; i < (int)words.size(); i++)
        if (!hasLetter(words[i]) && hasDigit(words[i])) f.push_back(words[i]);
    for (int i = 0; i < (int)words.size(); i++)
        if (hasLetter(words[i]) && hasDigit(words[i])) f.push_back(words[i]);
    printList("Обратный порядок", a);
    printList("По алфавиту", b);
    printList("Без цифр", c);
    printList("С одинаковыми буквами", d);
    printList("Первая буква повторяется", e);
    printList("Буквы, цифры, смешанные", f);
}

string removeChars(string w, string del) {
    string r = "";
    for (int i = 0; i < (int)w.length(); i++)
        if (!hasChar(del, w[i])) r += w[i];
    return r;
}

string digitsToLetters(string w) {
    string r = "";
    for (int i = 0; i < (int)w.length(); i++) {
        if (w[i] >= '1' && w[i] <= '9') r += (char)('a' + (w[i] - '1'));
        else r += w[i];
    }
    return r;
}

string digitsToEnd(string w) {
    string a = "", b = "";
    for (int i = 0; i < (int)w.length(); i++) {
        if (isDigit(w[i])) b += w[i];
        else a += w[i];
    }
    return a + b;
}

void columns(vector<string>& words) {
    int n = (int)words.size();
    int cols = 2;
    if (n > 10) cols = 3;
    vector<int> width(cols, 0);
    for (int i = 0; i < n; i++)
        if ((int)words[i].length() > width[i % cols]) width[i % cols] = (int)words[i].length();
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < width[i % cols] - (int)words[i].length(); k++) cout << " ";
        cout << words[i] << "  ";
        if (i % cols == cols - 1 || i == n - 1) cout << endl;
    }
}

void task4(vector<string>& words, string del) {
    cout << "\n--- Преобразование слов ---\n";
    vector<string> a, b, c, d;
    for (int i = 0; i < (int)words.size(); i++) {
        string w = words[i];
        string up = w;
        up[0] = toUp(up[0]);
        a.push_back(up);
        b.push_back(removeChars(w, del));
        c.push_back(digitsToLetters(w));
        d.push_back(digitsToEnd(w));
    }
    printList("Первая буква большая", a);
    cout << "Длины: ";
    for (int i = 0; i < (int)words.size(); i++) cout << words[i] << "=" << words[i].length() << " ";
    cout << endl;
    printList("Без выбранных символов", b);
    printList("Цифры в буквы", c);
    printList("Цифры в конец", d);
    cout << "Вертикально:\n";
    for (int i = 0; i < (int)words.size(); i++) {
        for (int j = 0; j < (int)words[i].length(); j++) cout << words[i][j] << endl;
        cout << endl;
    }
    cout << "Колонки:\n";
    columns(words);
}

vector<int> simpleSearch(const string& t, const string& p) {
    vector<int> res;
    int n = (int)t.length(), m = (int)p.length();
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && t[i + j] == p[j]) j++;
        if (j == m) res.push_back(i);
    }
    return res;
}

vector<int> kmp(const string& t, const string& p) {
    vector<int> res;
    int n = (int)t.length(), m = (int)p.length();
    if (m == 0) return res;
    vector<int> pi(m, 0);
    int k = 0;
    for (int i = 1; i < m; i++) {
        while (k > 0 && p[k] != p[i]) k = pi[k - 1];
        if (p[k] == p[i]) k++;
        pi[i] = k;
    }
    k = 0;
    for (int i = 0; i < n; i++) {
        while (k > 0 && p[k] != t[i]) k = pi[k - 1];
        if (p[k] == t[i]) k++;
        if (k == m) {
            res.push_back(i - m + 1);
            k = pi[k - 1];
        }
    }
    return res;
}

vector<int> boyerMoore(const string& t, const string& p) {
    vector<int> res;
    int n = (int)t.length(), m = (int)p.length();
    if (m == 0) return res;
    int bad[256];
    for (int i = 0; i < 256; i++) bad[i] = -1;
    for (int i = 0; i < m; i++) bad[(unsigned char)p[i]] = i;
    vector<int> shift(m + 1, 0), border(m + 1, 0);
    int i = m, j = m + 1;
    border[i] = j;
    while (i > 0) {
        while (j <= m && p[i - 1] != p[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = border[j];
        }
        i--;
        j--;
        border[i] = j;
    }
    j = border[0];
    for (i = 0; i <= m; i++) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = border[j];
    }
    int s = 0;
    while (s <= n - m) {
        j = m - 1;
        while (j >= 0 && p[j] == t[s + j]) j--;
        if (j < 0) {
            res.push_back(s);
            s += shift[0];
        } else {
            int a = shift[j + 1];
            int b = j - bad[(unsigned char)t[s + j]];
            if (a > b) s += a;
            else s += b;
        }
    }
    return res;
}

vector<int> search(int type, const string& t, const string& p) {
    if (type == 1) return simpleSearch(t, p);
    if (type == 2) return kmp(t, p);
    return boyerMoore(t, p);
}

double measure(int type, const string& t, const string& p, int times) {
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < times; i++) search(type, t, p);
    auto end = chrono::steady_clock::now();
    return chrono::duration<double, milli>(end - start).count() / times;
}

void printPos(string name, vector<int>& v) {
    cout << name << ": ";
    if (v.empty()) cout << "не найдено";
    for (int i = 0; i < (int)v.size(); i++) cout << v[i] << " ";
    cout << endl;
}

void task5(string text, string p) {
    cout << "\n--- Поиск подстроки ---\n";
    vector<int> a = simpleSearch(text, p);
    vector<int> b = kmp(text, p);
    vector<int> c = boyerMoore(text, p);
    printPos("Линейный", a);
    printPos("КМП", b);
    printPos("Бойер-Мур", c);
    if (a == b && b == c) cout << "Результаты совпадают\n";
    else cout << "Результаты НЕ совпадают\n";

    cout << "\nВремя в мс (среднее за прогон)\n";
    cout << "Алфавит\tТекст\tОбразец\tЛинейный\tКМП\tБойер-Мур\n";
    string alpha[2] = {"ab", "abcdefghijklmnopqrstuvwxyz"};
    int sizes[3] = {1000, 10000, 100000};
    int lens[3] = {3, 10, 50};
    srand(1);
    for (int x = 0; x < 2; x++) {
        for (int y = 0; y < 3; y++) {
            string t = "";
            for (int i = 0; i < sizes[y]; i++) t += alpha[x][rand() % (int)alpha[x].length()];
            for (int z = 0; z < 3; z++) {
                string pat = "";
                for (int i = 0; i < lens[z]; i++) pat += t[sizes[y] / 2 + i];
                int times = 200;
                if (sizes[y] > 10000) times = 20;
                printf("%d\t%d\t%d\t%.4f\t\t%.4f\t%.4f\n", (int)alpha[x].length(), sizes[y], lens[z],
                       measure(1, t, pat, times), measure(2, t, pat, times), measure(3, t, pat, times));
            }
        }
    }
}

int min3(int a, int b, int c) {
    int m = a;
    if (b < m) m = b;
    if (c < m) m = c;
    return m;
}

int levenshtein(string a, string b) {
    int n = (int)a.length(), m = (int)b.length();
    vector<vector<int> > d(n + 1, vector<int>(m + 1, 0));
    for (int i = 0; i <= n; i++) d[i][0] = i;
    for (int j = 0; j <= m; j++) d[0][j] = j;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cost = 1;
            if (a[i - 1] == b[j - 1]) cost = 0;
            d[i][j] = min3(d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + cost);
        }
    }
    return d[n][m];
}

int main() {
    string line, text;
    cout << "Ввод: 1 - с клавиатуры, 2 - из файла: ";
    getline(cin, line);
    if (line == "2") {
        cout << "Имя файла: ";
        getline(cin, line);
        ifstream f(line.c_str());
        text = "";
        while (getline(f, line)) text += line + " ";
    } else {
        cout << "Введите слова (в конце точка): ";
        getline(cin, text);
    }
    string del, pattern, w1, w2;
    cout << "Какие символы удалить из слов: ";
    getline(cin, del);
    cout << "Какую подстроку искать: ";
    getline(cin, pattern);
    cout << "Левенштейн, первое слово: ";
    getline(cin, w1);
    cout << "Левенштейн, второе слово: ";
    getline(cin, w2);

    vector<string> words, marks;
    readWords(text, words, marks);
    string edited = editText(words, marks);
    cout << "\nОтредактированный текст:\n" << edited << endl;

    vector<string> low;
    for (int i = 0; i < (int)words.size(); i++) low.push_back(lowerStr(words[i]));

    task3(low);
    task4(low, lowerStr(del));
    task5(edited, pattern);

    cout << "\n--- Расстояние Левенштейна ---\n";
    cout << w1 << " -> " << w2 << ": " << levenshtein(w1, w2) << endl;
    return 0;
}
