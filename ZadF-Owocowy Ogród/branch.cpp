//Patrycja Jaworska
#include "branch.hpp"
#include "fruit.hpp"
#include "tree.hpp"
#include "garden.hpp"
#include <cstdlib>

BRANCH_CLASS::BRANCH_CLASS() {
        length=0;
        height=0;
        fruitsTotal=0;
        weightsTotal=0;
        firstFruit=NULL;
        treeRodzic=NULL;
        branchNext=NULL;
}
BRANCH_CLASS::BRANCH_CLASS(unsigned int h,TREE_CLASS *ptr){
        length=0;
        height=h;
        fruitsTotal=0;
        weightsTotal=0;
        firstFruit=NULL;
        treeRodzic=ptr;
        branchNext=NULL;
}
BRANCH_CLASS::BRANCH_CLASS(unsigned int h) {
        height=h;
        length=0;
        fruitsTotal=0;
        weightsTotal=0;
        firstFruit=NULL;
        treeRodzic=NULL;
        branchNext=NULL;
}
BRANCH_CLASS::BRANCH_CLASS(BRANCH_CLASS& copy) {
        length=copy.length;
        fruitsTotal=copy.fruitsTotal;
        weightsTotal=copy.weightsTotal;
        firstFruit=NULL;
        treeRodzic=NULL;
        branchNext=NULL;
        FRUIT_CLASS* help=copy.firstFruit;
        FRUIT_CLASS* prev=NULL;

        while (help!=NULL) {
                FRUIT_CLASS* nowy_fruit=new FRUIT_CLASS(*help);
                nowy_fruit->setBranchRodzic(this);
                if (prev==NULL) {
                        firstFruit=nowy_fruit;
                }
                else {
                        prev->setFruitNext(nowy_fruit);
                }
                prev=nowy_fruit;
                help=help->getFruitNext();
        }
}
BRANCH_CLASS::~BRANCH_CLASS() {
        FRUIT_CLASS* help=firstFruit;
        while(help!=NULL) {
                FRUIT_CLASS* temp=help->getFruitNext();
                delete help;
                help=temp;
        }
}

unsigned int BRANCH_CLASS::getFruitsTotal() {
        return fruitsTotal;
}
unsigned int BRANCH_CLASS::getWeightsTotal() {
        return weightsTotal;
}
unsigned int BRANCH_CLASS::getHeight() {
        return height;
}
unsigned int BRANCH_CLASS::getLength() {
        return length;
}
void BRANCH_CLASS::growthBranch() {
        length++;
        FRUIT_CLASS* help=firstFruit;
        FRUIT_CLASS* prev=NULL;
        while(help!=NULL) {
                help->growthFruit();
                prev=help;
                help=help->getFruitNext();
        }
        if(length%2==0) {
                FRUIT_CLASS* nowy=new FRUIT_CLASS(length,this);
                if (prev!=NULL) {
                        prev->setFruitNext(nowy);
                }
                else
                        firstFruit=nowy;
                fruitsTotal++;
                if (treeRodzic!=NULL) {
                        treeRodzic->setFruitsTotal(1,1);
                        if (treeRodzic->getGardenPointer()!=NULL) {
                                treeRodzic->getGardenPointer()->setFruitsTotal(1,1);
                        }
                }
        }
}
void BRANCH_CLASS::fadeBranch() {
        if (length>0) length--;
        FRUIT_CLASS* help=firstFruit;
        FRUIT_CLASS* prev=NULL;
        bool wykonaj=true;
        while(help!=NULL) {
                if (help->getWeight()!=0)
                        help->fadeFruit();
                if (help->getLength()>length) {
                        if (fruitsTotal>0 && help->getLength()%2==0)
                                fruitsTotal--;
                        if (treeRodzic!=NULL && help->getLength()%2==0)
                        {
                                treeRodzic->setFruitsTotal(0, 1);
                                if (treeRodzic->getGardenPointer()!=NULL) {
                                        treeRodzic->getGardenPointer()->setFruitsTotal(0, 1);
                                }
                        }
                        FRUIT_CLASS* usun=help;
                        if (prev==NULL) {
                                firstFruit=help->getFruitNext();
                                help=help->getFruitNext();
                        }
                        else {
                                prev->setFruitNext(help->getFruitNext());
                                help=help->getFruitNext();
                        }
                        delete usun;
                        wykonaj=false;
                }
                if (wykonaj==true) {
                        prev=help;
                        help=help->getFruitNext();
                }

        }
}
void BRANCH_CLASS::cutBranch(unsigned int maxiL) {
        if (length>maxiL) length=maxiL;
        FRUIT_CLASS* help=firstFruit;
        FRUIT_CLASS* prev=NULL;
        bool wykonaj=true;
        while(help!=NULL) {
                if (help->getLength()>maxiL) {
                        FRUIT_CLASS* usun=help;
                        if (prev==NULL) {
                                firstFruit=help->getFruitNext();
                                help=help->getFruitNext();
                        }
                        else {
                                prev->setFruitNext(help->getFruitNext());
                                help=help->getFruitNext();
                        }
                        setFruitsTotal(0,1);
                        changeWeightsTotal(0,usun->getWeight());
                        if (treeRodzic != NULL)
                        {
                                treeRodzic->setFruitsTotal(0, 1);
                                treeRodzic->changeWeightsTotal(0, usun->getWeight());
                                if (treeRodzic->getGardenPointer()!=NULL) {
                                        treeRodzic->getGardenPointer()->setFruitsTotal(0, 1);
                                        treeRodzic->getGardenPointer()->changeWeightsTotal(0, usun->getWeight());
                                }
                        }
                        delete usun;
                        wykonaj=false;
                }
                if (wykonaj==true) {
                        prev=help;
                        help=help->getFruitNext();
                }

        }
}
void BRANCH_CLASS::harvestBranch(unsigned int miniW) {
        FRUIT_CLASS* help=firstFruit;
        while(help!=NULL) {
                if (help->getWeight()>=miniW) {
                        help->pluckFruit();
                }
                help=help->getFruitNext();
        }
}
FRUIT_CLASS *BRANCH_CLASS::getFruitPointer(unsigned int len) {
        FRUIT_CLASS* help=firstFruit;
        while(help!=NULL) {
                if (help->getLength()==len) {
                        return help;
                }
                help=help->getFruitNext();
        }
        return NULL;
}
TREE_CLASS *BRANCH_CLASS::getTreePointer() {
        return treeRodzic;
}
//
void BRANCH_CLASS::changeWeightsTotal(unsigned int c,unsigned int x) {
        if (c==1) {
                weightsTotal+=x;
        }
        else if (c==0) {
                if (weightsTotal>x)
                        weightsTotal-=x;
                else
                        weightsTotal=0;
        }
}
void BRANCH_CLASS::setFruitsTotal(unsigned int c,unsigned int x) {
        if (c==1) {
                fruitsTotal+=x;
        }
        else if (c==0) {
                if (fruitsTotal>x)
                        fruitsTotal-=x;
                else
                        fruitsTotal=0;
        }
}
BRANCH_CLASS* BRANCH_CLASS::getNextBranch() {
        return branchNext;
}
void BRANCH_CLASS::setNextBranch(BRANCH_CLASS* x) {
        branchNext=x;
}
void BRANCH_CLASS::setTreeRodzic(TREE_CLASS* rodzic) {
        treeRodzic=rodzic;
}
void BRANCH_CLASS::setHeight(unsigned int h) {
        height=h;
}
FRUIT_CLASS* BRANCH_CLASS::getFirstFruit() {
        return firstFruit;
}