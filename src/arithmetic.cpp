// ���������� ������� � ������� ��� ���������� �������������� ���������
#include "arithmetic.h"
#include <iostream>
#include <stdexcept>
#include <cmath>

string intToString(int num) {

    if (num == 0) {
        return "0";
    }
    string res = "";

    while (num > 0) {
        int dig = num % 10;          
        char c = '0' + dig;          
        res = c + res;         
        num = num / 10;                
    }
    return res;
}

TPostfix::TPostfix(string &str){
    infix = str;
    
    int max_size = infix.length();
    lexems = new string[max_size]();
    var_names = new string[max_size]();
    
    segment_Lexems();
    Errors();
    makePostfix();
}
TPostfix::~TPostfix(){
    delete[] lexems;
    delete[] var_names;

    size_lexems = 0;
    size_var = 0;
    infix = "";
    postfix = "";
    var = "";
}
bool TPostfix::isOperator(char x){
    if (x == '-' || x == '+' || x == '*' || x == '/') {
        return true;
    }
    return false;
}
bool TPostfix::isDig(char x){
    if ((x >= '0' && x <= '9') || x == '.'|| x == 'e') {
        return true;
    }
    return false;
}
bool TPostfix::isVal(char x){
    if ((x >= 'a' && x <= 'z') || (x >= 'A' && x <= 'Z')) {
        return true;
    }
    return false;
}
int TPostfix::operation_Priority(char x){
    if (x == '(' || x == ')') return 0;
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/') return 2;
    if (x == '~') return 3; 
    return -1;
}
string TPostfix::GetInf(){
    return infix;
}
string TPostfix::GetPost(){
    return postfix;
}
string TPostfix::GetOperand(){
    return var;
}
void TPostfix::segment_Lexems(){
    size_lexems = 0; 
    size_var = 0;
    var = "";
    size_t len = infix.length();
    size_t pos_s = 0;
    bool flag = true;

    while(pos_s < len){

        char symbol = infix[pos_s];

        if(symbol == ' '){
            pos_s++;
            continue;
        }
        if(symbol == '(' || symbol == ')' || isOperator(symbol)){
            
            if(symbol == '-' && flag == true){
                lexems[size_lexems] = "~";
                size_lexems++;
            }else{
                lexems[size_lexems] = "";
                lexems[size_lexems].push_back(symbol);
                size_lexems++;
            }

            if (symbol == '(' || isOperator(symbol)) {
                flag = true; 
            } else {
                flag = false; 
            }
            pos_s++;

            }else if (isDig(symbol)) {

            string num = "";
            while (pos_s < len && isDig(infix[pos_s])) {

                    if (infix[pos_s] == 'e' && (pos_s + 1 < len) && infix[pos_s+1] == '-') {
                        
                        num.push_back(infix[pos_s]); 
                        pos_s++;
                        num.push_back(infix[pos_s]); 
                        pos_s++;
                        continue;
                    }
                num.push_back(infix[pos_s]);
                pos_s++;
            }
            lexems[size_lexems] = num;
            size_lexems++;
            flag = false; 

            }else if (isVal(symbol)) {
            string name = "";
            name.push_back(symbol); 
            pos_s++;                
            
            lexems[size_lexems] = name;
            size_lexems++;
            
            bool isNew = true;

            for (int j = 0; j < size_var; j++) {
                if (var_names[j] == name) {
                    isNew = false;
                    break;
                }
            }
            if (isNew == true) {

                var += name + " ";
                var_names[size_var] = name;
                size_var++;
            }
            flag = false; 
        }
    }
}

void TPostfix::makePostfix(){

    Tstack<string> stack;
    postfix = "";

    for (size_t i = 0; i < size_lexems; i++){
        string symbol = lexems[i];
        char first_s = symbol[0]; 

        if (isVal(first_s) || isDig(first_s)) {
            postfix += symbol + " ";
            continue;
        }
        switch(first_s){
            case '(':
                stack.push(symbol);
                break;
            case ')':
                while(!stack.isEmpty() && stack.top() != "("){
                    postfix += stack.pop() + " ";
                }
                if(!stack.isEmpty()){
                    stack.pop();
                }else{
                    throw invalid_argument("Extra ')' ");
                }

                break;
            case '~':
                stack.push(symbol);
                break;
            case '+': case '-': case '*': case '/':
                while (!stack.isEmpty() && stack.top() != "(") {
                    
                    char stack_s = stack.top()[0]; 
                    
                    int top_pr = operation_Priority(stack_s);
                    int curr_pr = operation_Priority(first_s);

                    if (top_pr >= curr_pr) {
                        postfix += stack.pop() + " ";
                    } else {
                        break; 
                    }
                }
                stack.push(symbol); 
                break;
            }
        }
        while (!stack.isEmpty()) {
            postfix += stack.pop() + " ";
        }
}
double TPostfix::MakeNum(string num){

    double res = 0.0;

    size_t pos_e = -1;
    for (size_t i = 0; i < num.length(); i++) {
        if (num[i] == 'e') {
            pos_e = i;
            break;
        }
    }
    
    if (pos_e != -1) {

        string before_e = "";
        for (size_t i = 0; i < pos_e; i++) {
            before_e.push_back(num[i]);
        }
        string after_e = "";

        for (size_t i = pos_e + 1; i < num.length(); i++) {
            after_e.push_back(num[i]);
        }

        double base = MakeNum(before_e);
        double power = MakeNum(after_e);
        
        return base*pow(10.0, power); 
    }

    int pos_dot = -1;

    for (size_t i = 0; i < num.length(); i++) {
        if (num[i] == '.') { 
            pos_dot = i;    
            break;          
        }
    }
    if(pos_dot == -1){

        if(num[0]== '~' || num[0] == '-'){
            for (size_t j = 1; j < num.size(); j++){

                res = res * 10.0 + static_cast<double>(num[j] - '0');
            }
            res*= -1.0;
        }else{

            for (size_t t = 0; t < num.size();t++){
                res = res * 10.0 + static_cast<double>(num[t] - '0');
            }
        }
        return res;
    }
    string before_dot = "";
    string after_dot = "";

    for (size_t i = 0; i < pos_dot; i++) {
        before_dot.push_back(num[i]);
    }
    for (size_t i = pos_dot + 1; i < num.length(); i++) {
        after_dot.push_back(num[i]);
    }

    for (size_t i = 0; i < before_dot.length(); i++) {
        res = res * 10.0 + (before_dot[i] - '0');
    }

    double num1 = 0.0;
    for (size_t i = 0; i < after_dot.length(); i++) {
        num1 = num1 * 10.0 + (after_dot[i] - '0');
    }

    double num2 = 1.0;
    for (size_t i = 0; i < after_dot.length(); i++) {
        num2 *= 10.0;
    }

    return res + (num1/num2);
}
double TPostfix::calculate() {
    Tstack<double> stack;

    double* mas_var = new double[size_var];
    if(size_var > 0){

        for (size_t i=0; i < size_var; i++){
            string num;
            cout << var_names[i] << "=";
            cin >> num;
            mas_var[i] = MakeNum(num);
        }
    }
    string str_new = "";
    string str = postfix + " ";

    for (size_t i = 0; i < str.length(); i++){

        if (str[i] != ' '){
            str_new += str[i];
        }else{

            if (str_new.empty()) continue;
            
            if (isDig(str_new[0])){
                stack.push(MakeNum(str_new));

            }else if (isVal(str_new[0])){

                for (int j = 0; j < size_var; j++){
                     if (var_names[j] == str_new){

                         stack.push(mas_var[j]);
                         break;
                     }
                }
            }else {
                char oper= str_new[0];

                if (oper == '~') { 
                    double value = stack.pop();
                    stack.push(value * (-1));
                }else{

                    double val_r = stack.pop();
                    double val_l = stack.pop();

                    switch(oper){
                        case '+':
                            stack.push(val_l + val_r);
                            break;
                        case '-':
                            stack.push(val_l - val_r);
                            break;
                        case '*':
                            stack.push(val_l * val_r);
                            break;
                        case '/':
                            if(abs(val_r) < 1e-20){
                                throw invalid_argument("Division by zero");
                            }
                            stack.push(val_l / val_r);
                            break;
                    }
                }
            }
            str_new = "";
        }
    }
    delete[] mas_var;
    return stack.pop();
}
void TPostfix::Errors() {
    if (size_lexems == 0) {
        throw invalid_argument("Empty input");
    }

    int balance = 0; 

    for (int i = 0; i < size_lexems; i++) {
        string curr = lexems[i]; 
        string next = "";        

        if (i + 1 < size_lexems) {
            next = lexems[i + 1];
        }

        if (isDig(curr[0])) {
            int dotCount = 0; 
            for (char c : curr) { 
                if (c == '.') {
                    dotCount++;
                }
            }

            if (dotCount > 1) {
                throw invalid_argument("Too many dots at pos " + intToString(i + 1));
            }
        }

        if (curr == "(") {
            balance++; 
        } 
        else if (curr == ")") {
            balance--; 
            
            if (balance < 0) {
                throw invalid_argument("Unexpected ')' at pos " + intToString(i + 1));
            }
        }

        if (isOperator(curr[0]) || curr == "~") {
            if (i == size_lexems - 1) {
                throw invalid_argument("Ends with operator at pos " + intToString(i + 1));
            }
            
            if (isOperator(next[0]) || next == "~") {
                throw invalid_argument("Two operators at pos " + intToString(i + 1));
            }
        }

        if (i == 0) {
            if (curr == "*" || curr == "/" || curr == ")") {
                throw invalid_argument("Invalid start at pos 1");
            }
        }
    }

    if (balance != 0) {
        throw invalid_argument("Unclosed bracket at pos " + intToString(size_lexems));
    }
}