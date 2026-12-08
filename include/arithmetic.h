#ifndef my_arith_h
#define my_arith_h

#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <map>


template<typename T>
class TPostfix
{
    private:
        string infix;
        string postfix = "";
        map<string, int> prioritets;
        map<string, double> operands;
        vector<string> leks;

    public:
        TPostfix() = default;
        TPostfix(string zap) = default;

        vector<string> toleks(const string& zap){
            size_t i = 0;
            while (i < zap.size()) {
                string prom = "";
                if (i < zap.size() && ((zap[i] >= '0' && zap[i] <= '9') || zap[i] == '.')) {
                    while (i < zap.size() && ((zap[i] >= '0' && zap[i] <= '9') || zap[i] == '.')) {
                        prom += zap[i];
                        i++;
                    }
                    leks.push_back(prom);
                    prom = "";
                }
                else if (zap[i] >= 'a' && zap[i] <= 'z') {
                    leks.push_back(string(1, zap[i]));
                    i++;
                }
                else if (zap[i] == '+' || zap[i] == '-' || zap[i] == '*' || zap[i] == '/' || zap[i] == '~' || zap[i] == '(' || zap[i] == ')') {
                    leks.push_back(string(1,zap[i]));
                    i++;
                }
                else{
                    i++;
                }

            }
        }

        string toPostfix() {
            string prom = "";
            for (int i = 0; i < infix.size(); i++) {

            }
        }

};