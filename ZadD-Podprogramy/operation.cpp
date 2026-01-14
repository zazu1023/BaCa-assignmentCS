//Patrycja Jaworska
#include <string>
#include <cstdarg>
using namespace std;

void o_skanujKropki(int x,int i,va_list &liczby,string *s) {
    if (i==x) return;
    char* liczba=va_arg(liczby,char*);
    s[i]=string(liczba);
    o_skanujKropki(x,i+1,liczby,s);
}

string Operation(string (*op)(int,const string* ),int x, const string* s){
    return op(x,s);
}
string Operation(string (*op)(int,const string* ),int x, ...){
    va_list liczby;
    va_start(liczby,x);
    string s[x];
    o_skanujKropki(x,0,liczby,s);
    va_end(liczby);
    return op(x,s);
}
void Operation(string* odp,string (*op)(int,const string* ),int x, ...){
    va_list liczby;
    va_start(liczby,x);
    string s[x];
    o_skanujKropki(x,0,liczby,s);
    va_end(liczby);
    *odp=op(x,s);
}
void Operation(string* odp,string (*op)(int,const string* ),int x, const string* s){
    *odp=op(x,s);
}
void Operation(string& odp,void (*op)(string*,int,const string* ),int x, const string* s){
    op(&odp,x,s);
}
void Operation(string& odp,void (*op)(string*,int,const string* ),int x, ...){
    va_list liczby;
    va_start(liczby,x);
    string s[x];
    o_skanujKropki(x,0,liczby,s);
    va_end(liczby);
    op(&odp,x,s);
}