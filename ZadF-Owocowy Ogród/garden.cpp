//Patrycja Jaworska
#include "branch.hpp"
#include "fruit.hpp"
#include "garden.hpp"
#include "tree.hpp"
#include <cstdlib>


GARDEN_CLASS::GARDEN_CLASS() {
    treesTotal=0;
    branchesTotal=0;
    fruitsTotal=0;
    weightsTotal=0;
    firstTree=NULL;
    lastTree=NULL;
    firstId=NULL;
}
GARDEN_CLASS::~GARDEN_CLASS() {
    TREE_CLASS* help=firstTree;
    while (help!=NULL) {
        TREE_CLASS* usun=help;
        help=help->getNextTree();
        delete usun;
    }
}
unsigned int GARDEN_CLASS::getTreesTotal() {
    return treesTotal;
}
unsigned int GARDEN_CLASS::getBranchesTotal() {
    return branchesTotal;
}
unsigned int GARDEN_CLASS::getFruitsTotal() {
    return fruitsTotal;
}
unsigned int GARDEN_CLASS::getWeightsTotal(){
    return weightsTotal;
}
void GARDEN_CLASS::plantTree() {
    TREE_CLASS* nowe=new TREE_CLASS();
    if (firstId!=NULL) {
        nowe->setNumber(firstId->getNumber()+1);
        if (firstId==firstTree) {
            if (firstTree==lastTree) {
                firstTree->setNextTree(nowe);
                nowe->setNextTree(NULL);
                nowe->setPrevTree(firstTree);
                lastTree=nowe;
                lastTree->setNumber(firstId->getNumber());
            }
            else {
                nowe->setPrevTree(firstTree);
                nowe->setNextTree(firstTree->getNextTree());
                firstTree->getNextTree()->setPrevTree(nowe);
                firstTree->setNextTree(nowe);
            }
        }
        else {
            nowe->setPrevTree(firstId);
            nowe->setNextTree(firstId->getNextTree());
            if (nowe->getNextTree()!=NULL) {
                firstId->getNextTree()->setPrevTree(nowe);
            }
            firstId->setNextTree(nowe);
        }
    }
    else {
        if (firstTree!=NULL) {
            if (firstTree->getNumber()!=0) {
                nowe->setNumber(0);
                nowe->setNextTree(firstTree);
                firstTree->setPrevTree(nowe);
                firstTree=nowe;
                firstTree->setNumber(0);
            }
            else if (firstTree==lastTree) {
                nowe->setNumber(1);
                firstTree->setNextTree(nowe);
                nowe->setPrevTree(firstTree);
                lastTree=nowe;
            }
            else {
                nowe->setNumber(lastTree->getNumber()+1);
                lastTree->setNextTree(nowe);
                nowe->setPrevTree(lastTree);
                lastTree=nowe;
            }
        }
        else {
            firstTree=nowe;
            lastTree=nowe;
            firstTree->setNumber(0);
            lastTree->setNumber(0);
        }
    }
    if (nowe!=NULL) {
        nowe->setGardenPointer(this);
    }
    treesTotal++;
            firstId=NULL;
            TREE_CLASS* start=firstTree;
            TREE_CLASS* koniec=lastTree;
            unsigned int i=lastTree->getNumber()+1-treesTotal;
            if (i==0 or firstTree->getNumber()!=0) {
                firstId=NULL;
                return;
            }
            while (i!=0 && start!=NULL && koniec!=NULL && start->getNumber()<=koniec->getNumber() && firstTree->getNumber()==0) {
                if (start->getNextTree()!=NULL) {
                    if (start->getNextTree()->getNumber()-start->getNumber()>1) {
                        firstId=start;
                        return;
                    }
                }
                if (koniec->getPrevTree()!=NULL) {
                    unsigned int diff=koniec->getNumber()-koniec->getPrevTree()->getNumber()-1;
                    if (diff>=1) {
                        i-=diff;
                        if (i==0) {
                            firstId=koniec->getPrevTree();
                            return;
                        }
                    }
                }
                start=start->getNextTree();
                koniec=koniec->getPrevTree();
            }
}
void GARDEN_CLASS::extractTree(unsigned int x) {
    TREE_CLASS* left=firstTree;
    TREE_CLASS* right=lastTree;
    while (left!=NULL && right!=NULL && left->getNumber()<=right->getNumber()) {
        TREE_CLASS* usun=NULL;
        unsigned int spr=lastTree->getNumber();
        if (left->getNumber()==x)
            usun=left;
        else if (right->getNumber()==x)
            usun=right;
        if (usun!=NULL){
            setBranchesTotal(0,usun->getBranchesTotal());
            changeWeightsTotal(0,usun->getWeightsTotal());
            setFruitsTotal(0,usun->getFruitsTotal());
            if (treesTotal==1) {
                delete usun;
                firstTree=NULL;
                lastTree=NULL;
                treesTotal--;
                return;
            }
            else{
                if (firstId!=NULL && usun->getNumber()<firstId->getNumber()) {
                    firstId=usun->getPrevTree();
                }
                if (usun==firstTree)
                {
                    firstTree=usun->getNextTree();
                    firstTree->setPrevTree(NULL);
                }
                 if (usun==lastTree)
                 {
                     lastTree=usun->getPrevTree();
                     lastTree->setNextTree(NULL);
                }
                 if (usun->getPrevTree()!=NULL && usun->getNextTree()!=NULL)
                 {
                     if (usun->getPrevTree()==firstTree)
                         firstTree->setNextTree(usun->getNextTree());
                     if (usun->getNextTree()==lastTree)
                         lastTree->setPrevTree(usun->getPrevTree());
                     usun->getPrevTree()->setNextTree(usun->getNextTree());
                     usun->getNextTree()->setPrevTree(usun->getPrevTree());
                 }
                treesTotal--;
                if (usun->getNumber()==spr) {
                    lastTree=usun->getPrevTree();
                    delete usun;
                    return;
                }
                delete usun;
                if (lastTree==NULL)
                    return;
                TREE_CLASS* start=firstTree;
                TREE_CLASS* koniec=lastTree;
                unsigned int i=lastTree->getNumber()+1-treesTotal;
                if (i==0 || (firstTree==lastTree) || firstTree->getNumber()!=0) {
                    firstId=NULL;
                    return;
                }
                if (firstTree->getNumber()==0)
                    firstId=NULL;
                while (i!=0 && start!=NULL && koniec!=NULL && start->getNumber()<=koniec->getNumber() && firstTree->getNumber()==0) {
                    if (start->getNextTree()!=NULL) {
                        if (start->getNextTree()->getNumber()-start->getNumber()>1) {
                            firstId=start;
                            return;
                        }
                    }
                    if (koniec->getPrevTree()!=NULL) {
                        unsigned int diff=koniec->getNumber()-koniec->getPrevTree()->getNumber()-1;
                        if (diff>=1) {
                            i-=diff;
                            if (i==0) {
                                firstId=koniec->getPrevTree();
                                return;
                            }
                        }
                    }
                    start=start->getNextTree();
                    koniec=koniec->getPrevTree();
                }
            }
            return;
        }
        left=left->getNextTree();
        right=right->getPrevTree();
    }
}
void GARDEN_CLASS::growthGarden() {
    TREE_CLASS* help=firstTree;
    while (help!=NULL) {
        help->growthTree();
        help=help->getNextTree();
    }
}
void GARDEN_CLASS::fadeGarden() {
    TREE_CLASS* help=firstTree;
    while (help!=NULL) {
        help->fadeTree();
        help=help->getNextTree();
    }
}
void GARDEN_CLASS::harvestGarden(unsigned int miniW) {
    TREE_CLASS* help=firstTree;
    while (help!=NULL) {
        help->harvestTree(miniW);
        help=help->getNextTree();
    }
}
TREE_CLASS* GARDEN_CLASS::getTreePointer(unsigned int x) {
    TREE_CLASS* start=firstTree;
    TREE_CLASS* last=lastTree;
    while (start!=NULL && last!=NULL && start->getNumber()<=last->getNumber()) {
        if (start->getNumber()==x)
            return start;
        if (last->getNumber()==x)
            return last;
        start=start->getNextTree();
        last=last->getPrevTree();
    }
    return NULL;
}
void GARDEN_CLASS::cloneTree(unsigned int x) {
    TREE_CLASS* klon=this->getTreePointer(x);
    if (klon==NULL)
        return;
    treesTotal++;
    TREE_CLASS* new_tree=new TREE_CLASS(*klon);
    new_tree->setGardenPointer(this);
    setBranchesTotal(1,new_tree->getBranchesTotal());
    changeWeightsTotal(1,new_tree->getWeightsTotal());
    setFruitsTotal(1,new_tree->getFruitsTotal());
    if (firstId==NULL) {
        if (firstTree!=NULL && firstTree->getNumber()==0) {
            //na koniec
            lastTree->setNextTree(new_tree);
            new_tree->setPrevTree(lastTree);
            new_tree->setNumber(lastTree->getNumber()+1);
            lastTree=new_tree;
        }
        else{
            //na poczatek lub nie istnieje
            if (firstTree==NULL) {
                firstTree=new_tree;
                firstTree->setNumber(0);
                lastTree=new_tree;
                lastTree->setNumber(0);
                firstId=firstTree;
                firstTree->setNumber(0);
            }
            else {
                firstTree->setPrevTree(new_tree);
                new_tree->setNextTree(firstTree);
                new_tree->setNumber(0);
                firstTree=new_tree;
                firstId=firstTree;
                firstId->setNumber(0);
                firstTree->setNumber(0);
            }

        }
    }
    else {
        new_tree->setNumber(firstId->getNumber()+1);

        if (firstId->getNextTree()==NULL)
        {
            lastTree=new_tree;
            new_tree->setNextTree(NULL);
            firstTree=new_tree;
        }
        else
        {
            new_tree->setNumber(firstId->getNumber()+1);
            new_tree->setNextTree(firstId->getNextTree());
            new_tree->setPrevTree(firstId);
            firstId->getNextTree()->setPrevTree(new_tree);
            firstId->setNextTree(new_tree);
            if (firstId==firstTree) {
                firstTree->setNextTree(new_tree);
            }
            //szukaj nowego first id
            firstId=NULL;
            TREE_CLASS* start=firstTree;
            TREE_CLASS* koniec=lastTree;
            unsigned int i=lastTree->getNumber()+1-treesTotal;
            if (i==0 or firstTree->getNumber()!=0) {
                firstId=NULL;
                return;
            }
            while (i!=0 && start!=NULL && koniec!=NULL && start->getNumber()<=koniec->getNumber() && firstTree->getNumber()==0) {
                if (start->getNextTree()!=NULL) {
                    if (start->getNextTree()->getNumber()-start->getNumber()>1) {
                        firstId=start;
                        return;
                    }
                }
                if (koniec->getPrevTree()!=NULL) {
                    unsigned int diff=koniec->getNumber()-koniec->getPrevTree()->getNumber()-1;
                    if (diff>=1) {
                        i-=diff;
                        if (i==0) {
                            firstId=koniec->getPrevTree();
                            return;
                        }
                    }
                }
                start=start->getNextTree();
                koniec=koniec->getPrevTree();
            }
        }
    }
}
//
void GARDEN_CLASS::changeWeightsTotal(unsigned int c,unsigned int x) {
    if (c==0) {
        if (weightsTotal>x) weightsTotal-=x;
        else weightsTotal=0;
    }
    else if (c==1) {
        weightsTotal+=x;
    }
}
void GARDEN_CLASS::setFruitsTotal(unsigned int c,unsigned int x) {
    if (c==0) {
        if (fruitsTotal>x) fruitsTotal-=x;
        else fruitsTotal=0;
    }
    else if (c==1) {
        fruitsTotal+=x;
    }
}
void GARDEN_CLASS::setBranchesTotal(unsigned int c,unsigned int x) {
    if (c==0) {
        if (branchesTotal>x) branchesTotal-=x;
        else branchesTotal=0;
    }
    else if (c==1) {
        branchesTotal+=x;
    }
}
TREE_CLASS* GARDEN_CLASS::getFirstTree() {
    return firstTree;
}
TREE_CLASS* GARDEN_CLASS::getLastTree() {
    return lastTree;
}
TREE_CLASS* GARDEN_CLASS::getFirstId() {
    return firstId;
}