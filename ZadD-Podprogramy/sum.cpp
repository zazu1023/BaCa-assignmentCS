//Patrycja Jaworska
#include <string>
#include <cstdarg>
using namespace std;
void przesun(string &s,int ile) {
  if (ile==0) return;
  s[ile-1]=s[ile-2];
  przesun(s,ile-1);
}
void dodajZero(string s,string &help,int i) {
  if (i==s.size()) return;
  if (i==0) {
    help=s[0];
    help+="0";
  }
  else help=help+s[i];
  dodajZero(s,help,i+1);
}
void naU1(string &s,int ile) {
  if (s[0]!='+' && s[0]!='-') {
    przesun(s,s.size());
  }
  if (s[0]!='-') s[0]='+';
  if (ile==0) return;
  if (s[0]=='-') {
    s[ile]=9-(s[ile]-'0')+'0';
  }
  naU1(s,ile-1);
  if (ile==s.size()) {
    if (s[0]=='-') s[0]='9';
    else s[0]='0';
    string help="";
    dodajZero(s,help,0);
    if (s[0]=='9') help[1]='9';
    s=help;
  }
}
void usunZera(string wynik,string &help,int i,bool czyZnak) {
  if (i==wynik.size()) return;
  if (i==0) help+=wynik[0];
  else if (wynik[i]!='0') czyZnak=true;
  if (czyZnak) help+=wynik[i];
  usunZera(wynik,help,i+1,czyZnak);
}
void zU1naNormal(string &wynik,int ile) {
  if (wynik[0]=='0') {
    wynik[0]='+';
    string help="";
    usunZera(wynik,help,0,false);
    wynik=help;
    return;
  }
  if (ile==0) {
    wynik[0]='-';
    string help="";
    usunZera(wynik,help,0,false);
    wynik=help;
    return;
  }
  wynik[ile]=(9-(wynik[ile]-'0'))+'0';
  zU1naNormal(wynik,ile-1);
  if (wynik=="-") wynik="0";
}
void uzupelnij(string &liczba,int maxi) {
  if (liczba.size()==maxi) return;
  char znak=liczba[0];
  if (znak!='9') liczba[0]='0';
  else liczba[0]='9';
  liczba=znak+liczba;
  uzupelnij(liczba,maxi);
}
void przepelnienie(string &wynik,int i,int carry) {
  if (carry==0) return;
  wynik[i-1]=wynik[i-1]+carry;
  carry=(wynik[i-1]-'0')/10;
  wynik[i]=(wynik[i]-'0')%10+'0';
  przepelnienie(wynik,i-1,carry);
}
void dodajDodatnie(string &wynik,string &liczba,int maxi,int carry) {
  if (liczba.size()<maxi) uzupelnij(liczba,maxi);
  if (wynik.size()<maxi) uzupelnij(wynik,maxi);
  if (maxi==0) {
    przepelnienie(wynik,wynik.size(),carry);
    return;
  }
  wynik[maxi-1]=wynik[maxi-1]+liczba[maxi-1]-'0'+carry;
  carry=(wynik[maxi-1]-'0')/10;
  wynik[maxi-1]=(wynik[maxi-1]-'0')%10+'0';
  dodajDodatnie(wynik,liczba,maxi-1,carry);
}
void dodawaj_jak_for(int x,const string* s,string &wynik,int i) {
  if (x==-1) return;
  string liczba=s[i];
  if (liczba=="-0") liczba="0";
  if (wynik!="0") {
    if (wynik[0]!='-' && wynik[0]!='+') wynik+='0';
    if (liczba[0]!='-' && liczba[0]!='+') liczba+='0';
    naU1(wynik,wynik.size());
    naU1(liczba,liczba.size());
    int maxi=0;
    if (wynik.size()>liczba.size()) {
      maxi=wynik.size();
    }
    else maxi=liczba.size();
    dodajDodatnie(wynik,liczba,maxi,0);
    zU1naNormal(wynik,wynik.size());
    zU1naNormal(liczba,liczba.size());
  }
  else wynik=liczba;
  return dodawaj_jak_for(x-1,s,wynik,i+1);
}
void usunZnak(string wynik,string &help,int i) {
  if (help.size()+1==wynik.size()) return;
  help+=wynik[i+1];
  usunZnak(wynik,help,i+1);
}
bool czySameZera(string wynik,int i) {
  if (i==wynik.size()) return true;
  if (wynik[i]!='+' && wynik[i]!='-' && wynik[i]!='0') return false;
  return czySameZera(wynik,i+1);
}
string Sum(int x, const string* s){
  string wynik="0";
  string help="";
  if (x==0) return wynik;
  dodawaj_jak_for(x-1,s,wynik,0);
  if (wynik[0]=='+') {
    usunZnak(wynik,help,0);
    wynik=help;
  }
  if (czySameZera(wynik,0)) wynik="0";
  return wynik;
}
void Sum(string *odp,int x, const string* s) {
  *odp=Sum(x,s);
}
void Sum(string &odp,int x, const string* s) {
  odp=Sum(x,s);
}

void skanujKropki(int x,int i,va_list &liczby,string *s) {
  if (i==x) return;
  char* liczba=va_arg(liczby,char*);
  s[i]=string(liczba);
  skanujKropki(x,i+1,liczby,s);
}
string Sum(int x,...){
  va_list liczby;
  va_start(liczby,x);
  string s[x];
  skanujKropki(x,0,liczby,s);
  va_end(liczby);
  return Sum(x,s);
}
void Sum(string *odp,int x,...){
  va_list liczby;
  va_start(liczby,x);
  string s[x];
  skanujKropki(x,0,liczby,s);
  va_end(liczby);
  Sum(*odp,x,s);
}
void Sum(string &odp,int x,...){
  va_list liczby;
  va_start(liczby,x);
  string s[x];
  skanujKropki(x,0,liczby,s);
  va_end(liczby);
  Sum(odp,x,s);
}