#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// БЛОК 1 №2
string defangIPaddr(string address) {
    string result;
    for (char c : address) {
        if (c == '.') result += "[.]";
        else result += c;
    }
    return result;
}

// БЛОК 2 №1 алгоритм «двух указателей»
bool isPalindrome(string s) {
    int left = 0;
    int right = s.size() - 1;

    while (left < right) {
        // Пропуск пробелов слева и справа
        if (s[left] == ' ') { left++; continue; }
        if (s[right] == ' ') { right--; continue; }

        if (s[left] != s[right]) return false;
        left++;
        right--;
    }
    return true;
}

// БЛОК 3 №1 (РЕКУРСИЯ)
int calculateScore(const string& word, const vector<int>& score) {
    int s = 0;
    for (char c : word) s += score[c - 'a'];
    return s;
}

int solveBlock3(int idx, vector<string>& words, vector<int>& count, const vector<int>& score) {
    if (idx == words.size()) return 0;

    // Вариант 1 не берем текущее слово
    int res = solveBlock3(idx + 1, words, count, score);

    // Вариант 2 пытаемся взять текущее слово
    vector<int> tempCount = count;
    bool canForm = true;
    for (char c : words[idx]) {
        if (--tempCount[c - 'a'] < 0) {
            canForm = false;
            break;
        }
    }

    if (canForm) {
        int currentScore = calculateScore(words[idx], score);
        res = max(res, currentScore + solveBlock3(idx + 1, words, tempCount, score));
    }

    return res;
}

// Вспомогательная функция 3
int getMaxScoreWords() {
    vector<string> words = {"dog", "cat", "dad", "good"};
    vector<char> letters = {'a','a','c','d','d','d','g','o','o'};
    vector<int> score(26, 0);

    cout << "Введите 26 значений score (через пробел):\n";
    for (int i = 0; i < 26; i++) cin >> score[i];

    vector<int> count(26, 0);
    for (char c : letters) count[c - 'a']++;

    return solveBlock3(0, words, count, score);
}

int main() {
    int choice;
    cout << "Выберите задание:\n1 - IP\n2 - Палиндром\n3 - Макс. счет\nВыбор: ";
    cin >> choice;
    cin.ignore(); 

    if (choice == 1) {
        string ip;
        cout << "IP: "; cin >> ip;
        cout << "Результат: " << defangIPaddr(ip) << endl;
    } 
    else if (choice == 2) {
        string s;
        cout << "Строка: "; getline(cin, s);
        cout << (isPalindrome(s) ? "true" : "false") << endl;
    } 
    else if (choice == 3) {
        cout << "Максимальный счет: " << getMaxScoreWords() << endl;
    }

    return 0;
}