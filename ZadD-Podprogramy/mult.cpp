//Patrycja Jaworska
#include <string>
#include <cstdarg>
using namespace std;
void s_przesun(string &s,int ile) {
  if (ile==0) return;
  s[ile-1]=s[ile-2];
  s_przesun(s,ile-1);
}
void s_dodajZero(string s,string &help,int i) {
  if (i==s.size()) return;
  if (i==0) {
    help=s[0];
    help+="0";
  }
  else help=help+s[i];
  s_dodajZero(s,help,i+1);
}
void s_naU1(string &s,int ile) {
  if (s[0]!='+' && s[0]!='-') {
    s_przesun(s,s.size());
  }
  if (s[0]!='-') s[0]='+';
  if (ile==0) return;
  if (s[0]=='-') {
    s[ile]=9-(s[ile]-'0')+'0';
  }
  s_naU1(s,ile-1);
  if (ile==s.size()) {
    if (s[0]=='-') s[0]='9';
    else s[0]='0';
    string help="";
    s_dodajZero(s,help,0);
    if (s[0]=='9') help[1]='9';
    s=help;
  }
}
void s_usunZera(string wynik,string &help,int i,bool czyZnak) {
  if (i==wynik.size()) return;
  if (i==0) help+=wynik[0];
  else if (wynik[i]!='0') czyZnak=true;
  if (czyZnak) help+=wynik[i];
  s_usunZera(wynik,help,i+1,czyZnak);
}
void s_zU1NaNormal(string &wynik,int ile) {
  if (wynik[0]=='0') {
    wynik[0]='+';
    string help="";
    s_usunZera(wynik,help,0,false);
    wynik=help;
    return;
  }
  if (ile==0) {
    wynik[0]='-';
    string help="";
    s_usunZera(wynik,help,0,false);
    wynik=help;
    return;
  }
  wynik[ile]=(9-(wynik[ile]-'0'))+'0';
  s_zU1NaNormal(wynik,ile-1);
  if (wynik=="-") wynik="0";
}
void s_uzupelnij(string &liczba,int maxi) {
  if (liczba.size()==maxi) return;
  char znak=liczba[0];
  if (znak!='9') liczba[0]='0';
  else liczba[0]='9';
  liczba=znak+liczba;
  s_uzupelnij(liczba,maxi);
}
void s_przepelnienie(string &wynik,int i,int carry) {
  if (carry==0) return;
  wynik[i-1]=wynik[i-1]+carry;
  carry=(wynik[i-1]-'0')/10;
  wynik[i]=(wynik[i]-'0')%10+'0';
  s_przepelnienie(wynik,i-1,carry);
}
void s_dodajDodatnie(string &wynik,string &liczba,int maxi,int carry) {
  if (liczba.size()<maxi) s_uzupelnij(liczba,maxi);
  if (wynik.size()<maxi) s_uzupelnij(wynik,maxi);
  if (maxi==0) {
    s_przepelnienie(wynik,wynik.size(),carry);
    return;
  }
  wynik[maxi-1]=wynik[maxi-1]+liczba[maxi-1]-'0'+carry;
  carry=(wynik[maxi-1]-'0')/10;
  wynik[maxi-1]=(wynik[maxi-1]-'0')%10+'0';
  s_dodajDodatnie(wynik,liczba,maxi-1,carry);
}
void s_dodawaj_jak_for(int x,const string* s,string &wynik,int i) {
  if (x==-1) return;
  string liczba=s[i];
  if (liczba=="-0") liczba="0";
  if (wynik!="0") {
    if (wynik[0]!='-' && wynik[0]!='+') wynik+='0';
    if (liczba[0]!='-' && liczba[0]!='+') liczba+='0';
    s_naU1(wynik,wynik.size());
    s_naU1(liczba,liczba.size());
    int maxi=0;
    if (wynik.size()>liczba.size()) {
      maxi=wynik.size();
    }
    else maxi=liczba.size();
    s_dodajDodatnie(wynik,liczba,maxi,0);
    s_zU1NaNormal(wynik,wynik.size());
    s_zU1NaNormal(liczba,liczba.size());
  }
  else wynik=liczba;
  return s_dodawaj_jak_for(x-1,s,wynik,i+1);
}
void s_usunZnak(string wynik,string &help,int i) {
  if (help.size()+1==wynik.size()) return;
  help+=wynik[i+1];
  s_usunZnak(wynik,help,i+1);
}
bool s_czySameZera(string wynik,int i) {
  if (i==wynik.size()) return true;
  if (wynik[i]!='+' && wynik[i]!='-' && wynik[i]!='0') return false;
  return s_czySameZera(wynik,i+1);
}
string s_Sum(int x, const string* s){
  string wynik="0";
  string help="";
  if (x==0) return wynik;
  s_dodawaj_jak_for(x-1,s,wynik,0);
  if (wynik[0]=='+') {
    s_usunZnak(wynik,help,0);
    wynik=help;
  }
  if (s_czySameZera(wynik,0)) wynik="0";
  return wynik;
}
void naString(int x,string &sMn) {
  if (x==0) return;
  char c=(x%10)+'0';
  sMn=c+sMn;
  naString(x/10,sMn);
}
void dodajZeraNaKoniec(string &sMn,int i) {
  if (i==0) return;
  sMn+='0';
  dodajZeraNaKoniec(sMn,i-1);
}
void mnozPoLiterce(char c,string wynik,int i,string &dodaj){
  if(i==-1) return;
  int mn=((wynik[i]-'0')*(c-'0'));
  string sMn="";
  naString(mn,sMn);
  if (sMn=="")sMn="0";
  if (i!=wynik.size()-1) dodajZeraNaKoniec(sMn,wynik.size()-1-i);
  const string sLiczby[2]={dodaj,sMn};
  dodaj=s_Sum(2,sLiczby);
  mnozPoLiterce(c,wynik,i-1,dodaj);
}
void pomnoz(string liczba, string wynik,int i,string &ret){
  if(i==-1) return;
  string dodaj="0";
  mnozPoLiterce(liczba[i],wynik,wynik.size()-1,dodaj);
  if (liczba.size()!=i+1) dodajZeraNaKoniec(dodaj,liczba.size()-1-i);
  const string s[2]={ret,dodaj};
  ret=s_Sum(2,s);
  pomnoz(liczba,wynik,i-1,ret);
}
void mult_for(int x,int i,const string* s,string &wynik,int &znakMinus){
  if(i==x) return;
  string liczba=s[i];
  if (liczba[0]=='-') znakMinus++;
  if (liczba[0]=='-' or liczba[0]=='+') {
    string help="";
    s_usunZnak(liczba,help,0);
    liczba=help;
  }
  string ret="0";
  pomnoz(liczba,wynik,liczba.size()-1,ret);
  wynik=ret;
  mult_for(x,i+1,s,wynik,znakMinus);
}
string Mult(int x, const string* s){
  string wynik="1";
  int znakMinus=0;
  if(x!=0) mult_for(x,0,s,wynik,znakMinus);
  else wynik="0";
  if (wynik!="0" and znakMinus%2!=0) wynik='-'+wynik;
  return wynik;
}

void Mult(string* odp, int x, const string* s) {
  *odp=Mult(x,s);
}
void Mult(string& odp, int x, const string* s) {
  odp=Mult(x,s);
}
void s_skanujKropki(int x,int i,va_list &liczby,string *s) {
  if (i==x) return;
  char* liczba=va_arg(liczby,char*);
  s[i]=string(liczba);
  s_skanujKropki(x,i+1,liczby,s);
}
string Mult(int x, ...){
  va_list liczby;
  va_start(liczby,x);
  string s[x];
  s_skanujKropki(x,0,liczby,s);
  va_end(liczby);
  return Mult(x,s);
}
void Mult(string *odp,int x,...){
  va_list liczby;
  va_start(liczby,x);
  string s[x];
  s_skanujKropki(x,0,liczby,s);
  va_end(liczby);
  Mult(*odp,x,s);
}
void Mult(string& odp, int x, ...) {
  va_list liczby;
  va_start(liczby,x);
  string s[x];
  s_skanujKropki(x,0,liczby,s);
  va_end(liczby);
  Mult(odp,x,s);
}