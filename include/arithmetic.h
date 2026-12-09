// объявление функций и классов для вычисления арифметических выражений


#include <stack.h>
#include <string>
#include <algorithm>
#include <iterator>
#include <sstream>

template <typename T>

class TPostfix {
private:
	string original_str;
	string RPN_str;
    TStack<T> stack_for_counting;
    TStack<char> stack_for_leading;
    T result;

    void ThrowError(const string& message, size_t position) {
        stack_for_leading.clr();

        string error = message + "\n";
        error += "Позиция: " + to_string(position + 1) + "\n";
        error += original_str + "\n";
        error += string(position, ' ') + "^";

        throw invalid_argument(error);
    }

public:

    TPostfix(string orig_str) {
        original_str = orig_str;
        this->leading_to_RPN();
        this->countPostfix();
    }

    string GetOriginalStr() { return original_str; }
    string GetRPNStr() { return RPN_str; }
    T GetResult() { return result; }


    void leading_to_RPN() {

        string num = "123456789";
        string op = "+-*/)";
        string new_str;
        size_t i = 0;
        int state = 0;
        //state
        // -1 - состояние ошибки чтения выкидываем ошибку
        // 0 - начало работы автомат ждет следующим один из 4 символов {'-' '0' '1,...,9' '('}
        // 1 - автомат получил '-' как начало числа ждет следующим один из 2 вариантов симоволов {'0' '1,...,9'} - дальнейшее чтение
        // 2 - автомат получил '0' как начало числа ждет следующим только ',' или выходит из чтения при встречи следующим {'+','-','*','/'}
        // 3 - автомат читет целую часть числа где первая цифра не '0' следующим ждет {'e' ',' '0,...,9'}-дальнейшее чтение или {'+','-','*','/'}-число прочитано
        // 4 - автомат в процесе чтения прешел к цифре "-0" ждет следующим только ',' 
        // 5 - автомат прочитал запятую ранее при чтение числа и читает дробную его часть сейчас ждет только '0,...,9'
        // 6 - автомат при прочтение числа встретил 'e' после нее ожидает {'-' '+' '0' '1,...,9'} иначе выходит с ошибкой
        // 7 - автомат ранее прочитал запятую и одно чилсло после нее ожидает {0,...,9 'e'} при встрече {'+','-','*','/'} прекращает чтение текущего числа
        // 8 - автомат ранее прочитал 'e' и следующим встретил '-' или '+' ждет только '1,...,9'
        // 9 - автомат считал 'e' и первое не нулевое число ждет '0,...,9' при встрече {'+','-','*','/'} прекращает чтение текущего числа
        // 10 - автомат считал последнее возможное число и начинает читать следующее 
        // 11 - встретили операцию после операции допустимо {'(' ')' '-' '0' '1,...,'9'`}
        // 12 - отдельное положение для обработки операций
        // 
        // 
        // операция на верхушке приоретенее или такая же по приоритету - тогда выталкиваем эдемент из стека и ложим наш туда если
        // приоритет нашей операции выше просто ложим в стек 
        while (i < original_str.length()) {

            switch (state) {
            case -1:
               
                ThrowError("Некорректный символ или нарушение синтаксиса",i - 1);
                break;

            case 0:  // начало работы автомата
                if (original_str[i] == '-') { 
                    state = 1; 
                    new_str.push_back(original_str[i]);
                }
                else if (original_str[i] == '0') { 
                    state = 2;
                    new_str.push_back(original_str[i]);
                }
                else if (num.find(original_str[i]) != string::npos) { 
                    state = 3;
                    new_str.push_back(original_str[i]);
                }
                else if (original_str[i] == '(') {
                    stack_for_leading.push_back('(');
                }
                else state = -1;
                i++;
                break;

            case 1: // автомат получил '-' в начале чтения числа
                if (original_str[i] == '0') {
                    state = 4;
                    new_str.push_back(original_str[i]);

                }
                else if (num.find(original_str[i]) != string::npos) {
                    state = 3; // ситуация аналогична тому если бы первым прочиталось число 1,...,9
                    new_str.push_back(original_str[i]);

                }
                else state = -1;
                i++;
                break;

            case 2: // автомат получил в начаале чтения числа 0
                if (original_str[i] == ',') {
                    state = 5;
                    new_str.push_back(original_str[i]);
                }
                else if (op.find(original_str[i]) != string::npos) {
                    state = 12;
                    new_str.push_back(' ');
                    break;
                }
                else state = -1;
                i++; 
                break;
            case 3: //автомат получил как начало числа '1,...,9'
                if (original_str[i] == ',') {
                    state = 5;
                    new_str.push_back(original_str[i]);
                }
                else if (num.find(original_str[i]) != string::npos || original_str[i] == '0') {
                    state = 3;
                    new_str.push_back(original_str[i]);
                }
                else if (original_str[i] == 'e') {
                    state = 6;
                    new_str.push_back(original_str[i]);
                }
                else if (op.find(original_str[i]) != string::npos) {
                    state = 12;
                    new_str.push_back(' ');
                    break;
                }
                else state = -1;

                i++;

                break;
                
            case 4:
                if (original_str[i] == ',') {
                    state = 5;
                    new_str.push_back(original_str[i]);
                }
                else state = -1;
                
                i++;

                break;

            case 5:
                if (num.find(original_str[i]) != string::npos || original_str[i] == '0') {
                    state = 7;
                    new_str.push_back(original_str[i]);
                }
                else state = -1;
                i++;
                break;
            case 6:
                if (original_str[i] == '-') {
                    state = 8;
                    new_str.push_back(original_str[i]);
                }
                else if (original_str[i] == '+') {
                    state = 8;
                    new_str.push_back(original_str[i]);
                }
                else if (num.find(original_str[i]) != string::npos) {
                    state = 9;
                    new_str.push_back(original_str[i]);
                }
                else if (original_str[i] == '0') {
                    state = 10;
                    new_str.push_back(original_str[i]);
                }
                else state = -1;
                i++;
                break;
            case 7:
                if (num.find(original_str[i]) != string::npos || original_str[i] == '0') {
                    new_str.push_back(original_str[i]);
                }
                else if (original_str[i] == 'e') {
                    state = 6;
                    new_str.push_back(original_str[i]);
                }
                else if (op.find(original_str[i]) != string::npos) {
                    state = 12;
                    new_str.push_back(' ');
                    break;
                }
                else state = -1; 
                i++;
                break;
               
            case 8:
                if (num.find(original_str[i]) != string::npos) {
                    state = 9;
                    new_str.push_back(original_str[i]);
                }
                else state = -1;
                i++;
                break;
            case 9:
                if (num.find(original_str[i]) != string::npos || original_str[i] == '0') {
                    new_str.push_back(original_str[i]);
                }
                else if (op.find(original_str[i]) != string::npos) {
                    state = 12;
                    new_str.push_back(' ');
                    break;
                }
                else state = -1;
                i++;
                break;
            case 10:
                if (op.find(original_str[i]) != string::npos) {
                    state = 12;
                    new_str.push_back(' ');
                    break;
                }
                else state = -1;
                i++;
                break; 
            
            // состояния отвечающие за обработку знаков
            case 12:
                if (original_str[i] == '+' || original_str[i] == '-') {
                    while (!(stack_for_leading.IsEmpty()) && stack_for_leading.top() != '(') {
                        new_str.push_back(stack_for_leading.pop());
                        new_str.push_back(' ');
                    }
                    stack_for_leading.push_back(original_str[i]);
                    new_str.push_back(' ');
                    state = 0;
                }
                else if (original_str[i] == '*' || original_str[i] == '/') {
                    if (stack_for_leading.IsEmpty() || stack_for_leading.top() == '-' || stack_for_leading.top() == '+') {
                        stack_for_leading.push_back(original_str[i]);
                        new_str.push_back(' ');
                    }
                    else {
                        while (!(stack_for_leading.IsEmpty()) && stack_for_leading.top() != '(' &&
                            stack_for_leading.top() != '+' && stack_for_leading.top() != '-') {
                            new_str.push_back(stack_for_leading.pop());
                            new_str.push_back(' ');
                        }
                        stack_for_leading.push_back(original_str[i]);

                    }
                    state = 0;
                }
                else if (original_str[i] == ')') {
                    while (1) {
                        if (!(stack_for_leading.IsEmpty()) && stack_for_leading.top() != '(') {
                            new_str.push_back(stack_for_leading.pop());
                            new_str.push_back(' ');
                        }
                        else if (!(stack_for_leading.IsEmpty()) && stack_for_leading.top() == '(') {
                            stack_for_leading.pop();
                            new_str.push_back(' ');
                            break;
                        }
                        else if (stack_for_leading.IsEmpty()) {
                            ThrowError("Отсутствует открывающая скобка", i);
                            break;
                        }
                    }
                }
                else state = -1;
                i++;
                break;
   

            }
        }

        int positiv_state_for_end[] = { 2,3,7,9,10,12 }; //коректные состояния для завершения работы автомата

        bool corect_state = find(begin(positiv_state_for_end),
            end(positiv_state_for_end), state) != end(positiv_state_for_end);

        if (corect_state == 0) {
            if (state == -1) {
                ThrowError("Некорректный символ", i - 1);
            }
            else {
                ThrowError("Незавершенное выражение", i);
            }
        }

        new_str.push_back(' ');

        while (!(stack_for_leading.IsEmpty())) {
            if (stack_for_leading.top() == '(') {
                ThrowError("Отсутствует закрывающая скобка", original_str.length());
            }

            new_str.push_back(stack_for_leading.pop());
            new_str.push_back(' ');
        }

        RPN_str = new_str;
        
    }

    void countPostfix() {
        T second_num;
        T first_num;
        stack_for_counting.clr();
        string tmp_num = "";
        string op = "+-*/";
        for (size_t i = 0; i < RPN_str.length(); i++) {
            if (RPN_str[i] != ' ') {
                tmp_num.push_back(RPN_str[i]);
            }
            
            else if (tmp_num.length() == 1 && op.find(tmp_num[0]) != string::npos) {
                if (stack_for_counting.GetSize() < 2) {
                    throw out_of_range("При счете постфиксной формы в стеке при встрече оператора оказалось недостаточно эл-ов");
                }
                second_num = stack_for_counting.pop();
                first_num = stack_for_counting.pop();
                switch (tmp_num[0]) {
                case '+':
                    stack_for_counting.push_back(first_num + second_num);
                    break;

                case '-':   
                    stack_for_counting.push_back(first_num - second_num);
                    break;

                case '*': 
                    stack_for_counting.push_back(first_num * second_num);
                    break;

                case '/':   
                    if (second_num == T(0)) {
                        throw logic_error("Деление на 0");
                    }
                    stack_for_counting.push_back(first_num / second_num);
                    break;
                }
                tmp_num = "";
            }
            else if (!tmp_num.empty()) {
                T num;
                replace(tmp_num.begin(), tmp_num.end(), ',', '.');

                istringstream stream(tmp_num);
                stream >> num;

                if (stream.fail() || !stream.eof()) {
                    throw invalid_argument(
                        "Невозможно преобразовать число " + tmp_num +" в указанный числовой тип");
                }

                stack_for_counting.push_back(num);
                tmp_num = "";
            }


        }
        if (stack_for_counting.GetSize() != 1) {
            throw logic_error("в конце подсчета постфиксной формы в стеке осталось несколько элементов");
        }
        result = stack_for_counting.pop();
            
    }

}; 