// ���������� ������� � ������� ��� ���������� �������������� ���������
#include "stack.h"
#include <string>

using namespace std;
class TPostfix
{
    private:
        string infix; 
        string postfix; 
        string var; 
        string* lexems;
        int size_lexems;
        int size_var;
        string* var_names;
    public:
        TPostfix(string& str); 
        ~TPostfix(); 

        bool isOperator(char x);  
        bool isDig(char x);
        bool isVal(char x);
        int operation_Priority(char x); 

        string GetInf(); 
        string GetPost();
        string GetOperand();

        void makePostfix(); 
        void segment_Lexems(); 
        void Errors();
        double MakeNum(string num);

        double calculate(); 
};