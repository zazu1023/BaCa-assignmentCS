//Patrycja Jaworska
#include <iostream>
#include <string>
using namespace std;
//Player
class PLAYER_CLASS {
protected:
    unsigned int maxiHealth;
    unsigned int currHealth;
    unsigned int attack;
    unsigned int agility;
    unsigned int obrona;
    virtual void die()=0;
public:
    virtual unsigned int getRemainingHealth()=0;
    virtual unsigned int getDamage()=0;
    virtual unsigned int getAgility()=0;
    virtual void takeDamage(unsigned int x)=0;
    virtual void applyWinnerReward()=0;
    virtual void cure()=0;
    virtual void printParams()=0;
    virtual void takeDamageSquad(unsigned int x) {
    }
    virtual string getId() {
        return "";
    }
    virtual unsigned int getMaxiHealth(){
        return 0;
    }
    virtual unsigned int getCurrHealth() {
        return 0;
    }
    virtual unsigned int getObrona() {
        return 0;
    }
    virtual void dieHelp() {
        die();
    }
};
//Caesar
class CAESAR_CLASS {
private:
    unsigned int ilePodsadnych=0;
    public:
    void judgeDeathOrLife(PLAYER_CLASS* gracz);
};
//ARENA
class ARENA_CLASS {
private:
    CAESAR_CLASS* cesarz;
    public:
    static unsigned int ileWalk;
    ARENA_CLASS(CAESAR_CLASS* x) {
        cesarz=x;
    }
    void fight(PLAYER_CLASS* graczA, PLAYER_CLASS* graczB) {
        ileWalk=0;
        if (graczA->getRemainingHealth()==0 || graczB->getRemainingHealth()==0)
            return;
        PLAYER_CLASS* first;
        PLAYER_CLASS* second;
        if (graczA->getAgility()>=graczB->getAgility()) {
            first=graczA;
            second=graczB;
        }
        else {
            first=graczB;
            second=graczA;
        }
        first->printParams();
        second->printParams();
        while (first->getRemainingHealth()>=10 && second->getRemainingHealth()>=10 && ileWalk<40) {
            second->takeDamage(first->getDamage());
            ileWalk++;
            second->printParams();
            if (second->getRemainingHealth()==0) {
                second->dieHelp();
                break;
            }
            if (second->getRemainingHealth()<10) {
                break;
            }
            first->takeDamage(second->getDamage());
            ileWalk++;
            first->printParams();
            if (first->getRemainingHealth()==0) {
                first->dieHelp();
                break;
            }
        }
        if (first->getCurrHealth()>0 or first->getRemainingHealth()>0) {
            cesarz->judgeDeathOrLife(first);
            first->printParams();
        }
        if (second->getCurrHealth()>0 or second->getRemainingHealth()>0) {
            cesarz->judgeDeathOrLife(second);
            second->printParams();
        }
        if (first->getCurrHealth()>0 or first->getRemainingHealth()>0) {
            first->applyWinnerReward();
            first->cure();
        }
        if (second->getCurrHealth()>0 or second->getRemainingHealth()>0) {
            second->applyWinnerReward();
            second->cure();
        }
        first->printParams();
        second->printParams();
    }
};
unsigned int ARENA_CLASS::ileWalk = 0;
//Human
class HUMAN_CLASS: virtual public PLAYER_CLASS {
protected:
    string id;
    unsigned int obrona;
    void die() {
        currHealth=0;
    }
public:
    HUMAN_CLASS(string idX) {
        id=idX;
        maxiHealth=200;
        currHealth=200;
        attack=30;
        agility=10;
        obrona=10;
    }
    string getId() {
        return id;
    }
    unsigned int getRemainingHealth() {
        return currHealth*100/maxiHealth;
    }
    unsigned int getAgility() {
        return agility;
    }
    unsigned int getDamage() {
        return attack;
    }
    void takeDamage(unsigned int x) {
        if (x<=obrona+agility)
            return;
        if (currHealth<=x-(obrona+agility)) {
            currHealth=0;
        }
        else {
            currHealth-=x-(obrona+agility);
        }
    }
    void takeDamageSquad(unsigned int x) {
        if (x<=obrona+agility)
            return;
        if (currHealth<=x-(obrona+agility)) {
            currHealth=0;
        }
        else {
            currHealth-=x-(obrona+agility);
        }
    }
    void printParams() {
        if (currHealth>0) {
            cout<<id<<":"
            <<maxiHealth<<":"
            <<currHealth<<":"
            <<(currHealth*100)/maxiHealth<<"%:"
            <<attack<<":"
            <<agility<<":"
            <<obrona<<endl;
        }
        else {
            cout<<id<<":R.I.P."<<endl;
        }
    }

    unsigned int getMaxiHealth() {
        return maxiHealth;
    }
    unsigned int getCurrHealth() {
        return currHealth;
    }
    unsigned int getObrona() {
        return obrona;
    }
    void applyWinnerReward() {
        attack+=2;
        agility+=2;
    }
    void cure() {
        currHealth=maxiHealth;
    }
};
//Beast
class BEAST_CLASS: virtual public PLAYER_CLASS {
protected:
    string id;
    void die() {
        currHealth=0;
    }
public:
    BEAST_CLASS(string idX) {
        id=idX;
        maxiHealth=150;
        currHealth=150;
        attack=40;
        agility=20;
        obrona=0;
    }
    string getId() {
        return id;
    }
    unsigned int getRemainingHealth() {
        return currHealth*100/maxiHealth;
    }
    unsigned int getAgility() {
        return agility;
    }
    unsigned int getDamage() {
        if (getRemainingHealth()>=25) {
            return attack;
        }
        return attack*2;
    }
    void takeDamage(unsigned int x) {
        if (x<=agility/2)
            return;
        if (x-agility/2>=currHealth)
            currHealth=0;
        else
            currHealth-=(x-agility/2);
    }
    void takeDamageSquad(unsigned int x) {
        if (x<=obrona/2+agility/2)
            return;
        if (currHealth<=x-(obrona/2+agility/2)) {
            currHealth=0;
        }
        else {
            currHealth-=x-(obrona/2+agility/2);
        }
    }
    void printParams() {
        if (currHealth>0) {
            cout<<id<<":"
            <<maxiHealth<<":"
            <<currHealth<<":"
            <<getRemainingHealth()<<"%:"
            <<getDamage()<<":"
            <<agility<<endl;
        }
        else {
            cout<<id<<":R.I.P."<<endl;
        }
    }

    unsigned int getMaxiHealth() {
        return maxiHealth;
    }
    unsigned int getCurrHealth() {
        return currHealth;
    }
    unsigned int getObrona() {
        return obrona;
    }
    void applyWinnerReward() {
        attack+=2;
        agility+=2;
    }
    void cure() {
        currHealth=maxiHealth;
    }

};
//Berserker
class BERSERKER_CLASS: public HUMAN_CLASS, public BEAST_CLASS{
protected:
    void die() {
        currHealth=0;
    }
    public:
    BERSERKER_CLASS(string humanId, string beastId): HUMAN_CLASS(humanId), BEAST_CLASS(beastId) {
        maxiHealth=200;
        currHealth=200;
        attack=35;
        agility=5;
        obrona=15;
    }
    string getId() {
        if (getRemainingHealth()>=25 or currHealth==0) {
            return HUMAN_CLASS::getId();
        }
        else {
            return BEAST_CLASS::getId();
        }
    }
    unsigned int getRemainingHealth() {
        return currHealth*100/maxiHealth;
    }
    unsigned int getDamage() {
        if (getRemainingHealth()>=25) {
            return HUMAN_CLASS::getDamage();
        }
        else {
            return BEAST_CLASS::getDamage();
        }
    }
    unsigned int getAgility() {
        if (getRemainingHealth()>=25) {
            return HUMAN_CLASS::getAgility();
        }
        else {
            return BEAST_CLASS::getAgility();
        }
    }
    void takeDamage(unsigned int x) {
        if (getRemainingHealth()>=25) {
            return HUMAN_CLASS::takeDamage(x);
        }
        else {
            return BEAST_CLASS::takeDamage(x);
        }
    }
    void takeDamageSquad(unsigned int x) {
        if (getRemainingHealth()>=25) {
            return HUMAN_CLASS::takeDamageSquad(x);
        }
        else {
            return BEAST_CLASS::takeDamageSquad(x);
        }
    }
    void printParams() {
        if (getRemainingHealth()>=25 or currHealth==0) {
            HUMAN_CLASS::printParams();
        }
        else {
            BEAST_CLASS::printParams();
        }
    }

    unsigned int getMaxiHealth() {
        return maxiHealth;
    }
    unsigned int getCurrHealth() {
        return currHealth;
    }
    unsigned int getObrona() {
        return obrona;
    }
    void applyWinnerReward() {
        attack+=2;
        agility+=2;
    }
    void cure() {
        currHealth=maxiHealth;
    }

};
//squad
class SQUAD_CLASS: public PLAYER_CLASS {
private:
    struct Node {
        PLAYER_CLASS* gracz;
        Node* next;
    };
    Node* firstNode;
    string id;
protected:
    void die() {
        Node* help=firstNode;
        while (help!=NULL) {
            help->gracz->dieHelp();
            help=help->next;
        }
        sortuj();
    }
public:
    SQUAD_CLASS(string idX) {
        id=idX;
        firstNode=NULL;
    };
    string getId(){
        return id;
    }
    bool cmpGraczy(PLAYER_CLASS* A,PLAYER_CLASS* B) {
        if (A->getId()>B->getId()) {
            return true;
        }
        if (A->getId()<B->getId()) {
            return false;
        }
        if (A->getMaxiHealth()>B->getMaxiHealth()) {
            return true;
        }
        if (A->getMaxiHealth()<B->getMaxiHealth()) {
            return false;
        }
        if (A->getCurrHealth()>B->getCurrHealth()) {
            return true;
        }
        if (A->getCurrHealth()<B->getCurrHealth()) {
            return false;
        }
        if (A->getRemainingHealth()>B->getRemainingHealth()) {
            return true;
        }
        if (A->getRemainingHealth()<B->getRemainingHealth()) {
            return false;
        }
        if (A->getDamage()>B->getDamage()) {
            return true;
        }
        if (A->getDamage()<B->getDamage()) {
            return false;
        }
        if (A->getAgility()>B->getAgility()) {
            return true;
        }
        if (A->getAgility()<B->getAgility()) {
            return false;
        }
        if (A->getObrona()>B->getObrona()) {
            return true;
        }
        if (A->getObrona()<B->getObrona()) {
            return false;
        }
        return false;
    }
    void sortuj() {
        if (firstNode==NULL)
            return;
        if (firstNode->next==NULL)
            return;
        bool czyZmiana=true;
        Node* help=firstNode;
        Node* prev=NULL;
        Node* zamien=NULL;
        while (czyZmiana) {
            czyZmiana=false;
            help=firstNode;
            prev=NULL;
            zamien=NULL;
            while (help!=NULL && help->next!=NULL) {
                if (cmpGraczy(help->gracz,help->next->gracz)) {
                    czyZmiana=true;
                    zamien=help->next;
                    help->next=zamien->next;
                    zamien->next=help;
                    if (prev!=NULL)
                        prev->next=zamien;
                    else
                        firstNode=zamien;
                    prev=zamien;
                }
                else {
                    prev=help;
                    help=help->next;
                }
            }
        }
    }
    void addPlayer(PLAYER_CLASS* player) {
        if (player->getRemainingHealth()==0)
            return;
        bool koniec=true;
        Node* help=new Node();
        help->gracz=player;

        Node* go=firstNode;
        if (go==NULL) {
            firstNode=help;
            help->next=NULL;
        }
        else {
            Node* prev=NULL;
            while (go!=NULL && koniec) {
                if (go->gracz==player) {
                    delete help;
                    return;
                }
                if (cmpGraczy(go->gracz,player)) {
                    if (prev==NULL) {
                        help->next=go;
                        firstNode=help;
                    }
                    else {
                        help->next=go;
                        prev->next=help;
                    }
                    koniec=false;
                    break;
                }
                prev=go;
                go=go->next;
            }
            if (koniec==true) {
                help->next=NULL;
                prev->next=help;
            }
        }
        sortuj();
    }
    unsigned int getRemainingHealth() {
        Node* help=firstNode;
        unsigned int maxiH=0;
        while (help!=NULL) {
            if (maxiH<help->gracz->getRemainingHealth())
                maxiH=help->gracz->getRemainingHealth();
            help=help->next;
        }
        return maxiH;
    }
    unsigned int getAgility() {
        Node* help=firstNode;
        unsigned int mini=999999;
        if (firstNode!=NULL)
            mini=firstNode->gracz->getAgility();
        while (help!=NULL) {
            if (mini>help->gracz->getAgility())
                mini=help->gracz->getAgility();
            help=help->next;
        }
        return mini;
    }
    unsigned int getDamage() {
        Node* help=firstNode;
        unsigned int suma=0;
        while (help!=NULL) {
            suma+=help->gracz->getDamage();
            help=help->next;
        }
        return suma;
    }
    void takeDamage(unsigned int x) {
        unsigned int ileGraczy=0;
        Node* help=firstNode;
        while (help!=NULL) {
            ileGraczy++;
            help=help->next;
        }
        if (ileGraczy==0)
            return;
        help=firstNode;
        Node* prev=NULL;
        while (help!=NULL) {
            help->gracz->takeDamageSquad(x/ileGraczy);
            if (help->gracz->getCurrHealth()==0) {
                Node* usun=help;
                if (help==firstNode) {
                    firstNode=help->next;
                    help=firstNode;
                    delete usun;
                }
                else {
                    prev->next=help->next;
                    help=help->next;
                    delete usun;
                }
            }
            else {
                prev=help;
                help=help->next;
            }
        }
        sortuj();
    }
    void takeDamageSquad(unsigned int x) {
        sortuj();
        return;
    }

    void applyWinnerReward() {
        Node* help=firstNode;
        while (help!=NULL) {
            help->gracz->applyWinnerReward();
            help=help->next;
        }
        sortuj();
    }
    void cure() {
        Node* help=firstNode;
        while (help!=NULL) {
            help->gracz->cure();
            help=help->next;
        }
        sortuj();
    }
    unsigned int getMaxiHealth() {
        Node* help=firstNode;
        unsigned int maxiH=0;
        while (help!=NULL) {
            if (maxiH<help->gracz->getMaxiHealth())
                maxiH=help->gracz->getMaxiHealth();
            help=help->next;
        }
        return maxiH;
    }
    unsigned int getCurrHealth() {
        Node* help=firstNode;
        unsigned int maxiCurrHealth=0;
        while (help!=NULL) {
            if (maxiCurrHealth<help->gracz->getCurrHealth())
                maxiCurrHealth=help->gracz->getCurrHealth();
            help=help->next;
        }
        return maxiCurrHealth;
    }
    unsigned int getObrona() {
        Node* help=firstNode;
        unsigned int maxiObrona=0;
        while (help!=NULL) {
            if (maxiObrona<help->gracz->getObrona())
                maxiObrona=help->gracz->getObrona();
            help=help->next;
        }
        return maxiObrona;
    }
    void printParams() {
        sortuj();
        Node* help=firstNode;
        unsigned int ileGraczy=0;
        while (help!=NULL) {
            ileGraczy++;
            help=help->next;
        }
        if (ileGraczy!=0 && getCurrHealth()!=0) {
            cout<<getId()<<":"
            <<ileGraczy<<":"
            <<getRemainingHealth()<<"%:"
            <<getDamage()<<":"
            <<getAgility()<<endl;
            help=firstNode;
            while (help!=NULL) {
                help->gracz->printParams();
                help=help->next;
            }
        }
        else {
            cout<<getId()<<":nemo"<<endl;
        }
    }
    ~SQUAD_CLASS(){
        Node* help=firstNode;
        while(help!=NULL) {
            Node* usun=help;
            help=help->next;
            delete usun;
        }
    }

};
void CAESAR_CLASS::judgeDeathOrLife (PLAYER_CLASS* gracz) {
    ilePodsadnych++;
    if (ilePodsadnych%3==0 && ARENA_CLASS::ileWalk%2==0) {
        gracz->dieHelp();
    }
}