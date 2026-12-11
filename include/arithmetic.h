#ifndef my_arith_h
#define my_arith_h

#include <iostream>
#include <vector>
#include <stdexcept>
#include <map>
#include <string>
#include "stack.h"

using namespace std;

template<typename T>
class TPostfix
{
    private:
        string infix;
        string postfix = "";
        map<string, int> prioritets = {
        {"+", 1},
        {"-", 1},
        {"*", 2},
        {"/", 2},
        {"~", 3},
        {"(", 0},
        {")", 0}
        };
        map<string, T> operands;
        vector<string> leks;

    public:
        TPostfix() = default;
        TPostfix(string zap) : infix(zap) {}


        void check_sckob(const string& zap) {
            size_t k_l_sk = 0;
            size_t k_p_sk = 0;
            for (int i = 0; i < zap.size(); i++) {
                if (zap[i] == ')') {
                    k_p_sk++;
                }
                else if (zap[i] == '(') {
                    k_l_sk++;
                }
                if (k_p_sk > k_l_sk) {
                    throw invalid_argument("Ошибка: появилась правая лишняя скобка, индекс ошибки: " + to_string(i));
                }
            }
            if (k_l_sk != k_p_sk) {
                throw invalid_argument("Ошибка: недостаточно закрывающих скобок");
            }
        }

        vector<string> toleks(const string& zap){
            check_sckob(zap);
            leks.clear();
            postfix.clear();
            size_t i = 0;
            int last_add = 0; // если последним добавили число - 1, операнд - 2, операцию - 3, скобка ('(') - 4, скобка (')') - 5
            while (i < zap.size()) {
                string prom = "";
                if (zap[i] == ' ') {
                    i++;
                }
                else if (i < zap.size() && (zap[i] >= '0' && zap[i] <= '9')){
                    size_t k_e = 0; // кол-во ешек
                    size_t k_t = 0; // кол-во точек
                    while (i < zap.size() && (zap[i] != '+' && zap[i] != '-' && zap[i] != '/' && zap[i] != '*') && ((zap[i] >= '0' && zap[i] <= '9') || zap[i] == '.' || zap[i] == 'e')) {
                        if (zap[i] == '.') {
                            if (k_t) {
                                throw invalid_argument("Ошибка: несколько точек у числа, индекс ошибки: " + to_string(i));
                            }
                            k_t += 1;
                            i++;
                            prom += '.';
                        }
                        else if (zap[i] >= '0' && zap[i] <= '9') {
                            prom += zap[i];
                            i++;
                        }
                        else if (i < zap.size() && zap[i] == 'e') {
                            if (k_e) {
                                throw invalid_argument("Ошибка: несколько e в числе, индекс ошибки: " + to_string(i));
                            }
                            k_e++;
                            i++;
                            prom += 'e';
                            if (i < zap.size() && zap[i] == '~') {
                                i++;
                                prom += '~';
                            }
                            if (i >= zap.size()) {
                                throw invalid_argument("Ошибка: число введено некорректно, индекс ошибки: " + to_string(i));
                            }
                            if (!(zap[i] >= '0' && zap[i] <= '9')) {
                                throw invalid_argument("Ошибка: после e нет степени, индекс ошибки: " + to_string(i));
                            }
                            while (i < zap.size() && (zap[i] >= '0' && zap[i] <= '9')) {
                                prom += zap[i];
                                i++;
                            }
                        }
                    }
                    if (last_add != 0 && last_add != 3 && last_add != 4) {
                        throw invalid_argument("Ошибка: по правилам ввода выражения мы не можем так ввести, индекс ошибки: " + to_string(i));
                    }
                    last_add = 1;
                    leks.push_back(prom);
                    prom = "";
                }
                else if (i < zap.size() && zap[i] >= 'a' && zap[i] <= 'z') {
                    if (last_add != 0 && last_add != 3 && last_add != 4) {
                        throw invalid_argument("Ошибка: по правилам ввода выражения мы не можем так ввести, индекс ошибки: " + to_string(i));
                    }
                    last_add = 2;
                    leks.push_back(string(1, zap[i]));
                    i++;
                    while (i < zap.size() && zap[i] == ' ') {
                        i++;
                    }
                    if (i < zap.size() && zap[i] >= 'a' && zap[i] <= 'z') {
                        throw invalid_argument("Ошибка: неверно указана переменная, индекс ошибки: " + to_string(i));
                    }
                }
                else if (i < zap.size() && (zap[i] == '+' || zap[i] == '-' || zap[i] == '*' || zap[i] == '/' || zap[i] == '~')) {
                    if (zap[i] == '~') {
                        if (last_add != 1 && last_add != 2 && last_add != 4 && last_add != 5) {
                            throw invalid_argument("Ошибка: неверное положение унарного минуса, индекс: " + to_string(i));
                        }   
                    }
                    else {
                        if (last_add != 1 && last_add != 2 && last_add != 5) {
                            throw invalid_argument("Ошибка: по правилам ввода выражения мы не можем так ввести, индекс: " + to_string(i));
                        }
                    }
                    last_add = 3;
                    leks.push_back(string(1,zap[i]));
                    i++;
                    while (i < zap.size() && zap[i] == ' ') {
                        i++;
                    }
                    if (i < zap.size() && (zap[i] == '+' || zap[i] == '-' || zap[i] == '*' || zap[i] == '/' || zap[i] == '~')) {
                        throw invalid_argument("Ошибка: два знака подряд, индекс ошибки: " + to_string(i));
                    }
                }
                else if (i < zap.size() && zap[i] == '(') {
                    if (last_add != 3 && last_add != 0 && last_add != 4) {
                        throw invalid_argument("Ошибка: по правилам ввода выражения мы не можем так ввести, индекс ошибки: " + to_string(i));
                    }
                    last_add = 4;
                    leks.push_back(string(1, zap[i]));
                    i++;
                }
                else if (i < zap.size() && zap[i] == ')') {
                    if (last_add != 2 && last_add != 1 && last_add != 5) {
                        throw invalid_argument("Ошибка: по правилам ввода выражения мы не можем так ввести, индекс ошибки: " + to_string(i));
                    }
                    last_add = 5;
                    leks.push_back(string(1, zap[i]));
                    i++;
                }
                else {
                    throw invalid_argument("Ошибка: неизвестный символ, индекс ошибки: " + to_string(i));
                }
            }
            if (last_add == 0) {
                throw invalid_argument("Ошибка: пустое выражение");
            }
            if (last_add == 3) {
                throw invalid_argument("Ошибка: выражение не может заканчиваться операцией!");
            }
            if (last_add == 4) {
                throw invalid_argument("Ошибка: выражение не может заканчиваться открывающейся скобкой!");
            }
            return leks;
        }

        string toPostfix(vector<string> leks) {
            string prom = "";
            TStack<string> st;
            for (int i = 0; i < leks.size(); i++) {
                if (!leks[i].empty() && (leks[i][0] >= 'a' && leks[i][0] <= 'z' || (leks[i][0] >= '0' && leks[i][0] <= '9'))) {
                    prom += leks[i] + " ";
                }
                else if (leks[i] == "(") {
                    st.push(leks[i]);
                }
                else if (leks[i] == ")") {
                    while (!st.isEmpty() && st.top() != "(") {
                        prom += st.top() + " ";
                        st.pop();
                    }
                    if (!st.isEmpty() && st.top() == "(") {
                        st.pop();
                    }
                }
                else {
                    while (!st.isEmpty() && prioritets[st.top()] >= prioritets[leks[i]] && st.top() != "(") {
                        prom += st.top() + " ";
                        st.pop();
                    }
                    st.push(leks[i]);
                }
            }
            while (!st.isEmpty()) {
                prom += st.top() + " ";
                st.pop();
            }
            postfix = prom;
            return prom;
        }
        T calculate() {
            TStack<T> st;
            if (postfix.empty()) {
                throw invalid_argument("Ошибка: выражение пустое");
            }

            string prom = "";

            for (int i = 0; i <= postfix.size(); i++) {
                if (i == postfix.size() || postfix[i] == ' ') {
                    if (prom.empty()) {
                        continue;
                    }
                    if ((prom[0] >= '0' && prom[0] <= '9')) {
                        size_t pos = prom.find('~');
                        if (pos != string::npos) {
                            prom[pos] = '-';
                        }
                        st.push(stod(prom));
                    }
                    else if (prom[0] >= 'a' && prom[0] <= 'z') {
                        if (operands.find(prom) == operands.end()) {
                            cout << "Введите значение переменной " << prom << ": ";
                            T value;
                            cin >> value;
                            operands[prom] = value;
                        }
                        st.push(operands[prom]);
                    }
                    else if (prom == "~") {
                        if (st.isEmpty()) {
                            throw invalid_argument("Недостаточно операндов");
                        }
                        T a = st.pop();
                        st.push(-a);
                    }
                    else if (prom == "+" || prom == "-" || prom == "*" || prom == "/") {
                        if (st.size() < 2) {
                            throw invalid_argument("Недостаточно операндов");
                        }
                        T b = st.pop();
                        T a = st.pop();
                        if (prom == "+") {
                            st.push(a + b);
                        }
                        else if (prom == "-") {
                            st.push(a - b);
                        }
                        else if (prom == "*") {
                            st.push(a * b);
                        }
                        else if (prom == "/") {
                            if (b == 0) {
                                throw invalid_argument("Ошибка: деление на ноль");
                            }
                            st.push(a / b);
                        }
                    }
                    prom = "";
                }
                else {
                    prom += postfix[i];
                }

            }
            if (st.size() != 1) {
                throw invalid_argument("Ошибка: выражение введено некорректно");
            }
            return st.pop();
        }
};

#endif