//Patrycja Jaworska
#include "branch.hpp"
#include "fruit.hpp"
#include "garden.hpp"
#include "tree.hpp"
#include <cstdlib>

TREE_CLASS::TREE_CLASS() {
    firstBranch=NULL;
    fruitsCount=0;
    height=0;
    length=0;
    weightsTotal=0;
    branchesTotal=0;
    numberTotal=0;
    treeNext=NULL;
    treePrev=NULL;
    gardenRodzic=NULL;
}
TREE_CLASS::TREE_CLASS(TREE_CLASS& copy) {
    height=copy.height;
    length=copy.length;
    fruitsCount=copy.fruitsCount;
    weightsTotal=copy.weightsTotal;
    firstBranch=NULL;
    gardenRodzic=NULL;
    treeNext=NULL;
    treePrev=NULL;
    branchesTotal=0;
    BRANCH_CLASS* help=copy.firstBranch;
    BRANCH_CLASS* prev=NULL;

    while (help!=NULL) {
        BRANCH_CLASS* nowy_branch=new BRANCH_CLASS(*help);
        branchesTotal++;
        nowy_branch->setHeight(help->getHeight());
        nowy_branch->setTreeRodzic(this);
        nowy_branch->setNextBranch(NULL);

        if (prev==NULL) {
            firstBranch=nowy_branch;
        }
        else {
            prev->setNextBranch(nowy_branch);
        }
        prev=nowy_branch;
        help=help->getNextBranch();
    }
}
TREE_CLASS::~TREE_CLASS() {
    BRANCH_CLASS* help=firstBranch;
    while (help!=NULL) {
        BRANCH_CLASS* usun=help;
        help=help->getNextBranch();
        delete usun;
    }
}
unsigned int TREE_CLASS::getBranchesTotal() {
    return branchesTotal;
}
unsigned int TREE_CLASS::getFruitsTotal() {
    return fruitsCount;
}
unsigned int TREE_CLASS::getWeightsTotal() {
    return weightsTotal;
}
unsigned int TREE_CLASS::getNumber() {
    return numberTotal;
}
unsigned int TREE_CLASS::getHeight() {
    return height;
}
void TREE_CLASS::growthTree() {
    height++;
    BRANCH_CLASS* help=firstBranch;
    BRANCH_CLASS* prev=NULL;
    while (help!=NULL) {
        help->growthBranch();
        prev=help;
        help=help->getNextBranch();
    }
    if (height%3==0) {
        BRANCH_CLASS* nowy=new BRANCH_CLASS(height,this);
        branchesTotal++;
        if (gardenRodzic!=NULL) {
            gardenRodzic->setBranchesTotal(1,1);
        }
        if (prev!=NULL)
            prev->setNextBranch(nowy);
        else
            firstBranch=nowy;
    }
}
void TREE_CLASS::fadeTree() {
    if (height>0) height--;
    BRANCH_CLASS* help=firstBranch;
    BRANCH_CLASS* prev=NULL;
    bool wykonaj=true;
    while (help!=NULL) {
        help->fadeBranch();
        if (help->getHeight()>height) {
            BRANCH_CLASS* usun=help;
            if (fruitsCount >= usun->getFruitsTotal())
                fruitsCount-=usun->getFruitsTotal();
            else
                fruitsCount=0;
            branchesTotal--;
            if (gardenRodzic!=NULL) {
                gardenRodzic->setFruitsTotal(0,usun->getFruitsTotal());
                gardenRodzic->setBranchesTotal(0,1);
            }
            if (prev==NULL) {
                firstBranch=help->getNextBranch();
            }
            else{
                prev->setNextBranch(help->getNextBranch());
            }
            help=help->getNextBranch();
            delete usun;
            wykonaj=false;
        }
        if (wykonaj) {
            prev=help;
            help=help->getNextBranch();
        }

    }
}
void TREE_CLASS::harvestTree(unsigned int miniW) {
    BRANCH_CLASS* help=firstBranch;
    while (help!=NULL) {
        help->harvestBranch(miniW);
        help=help->getNextBranch();
    }
}
void TREE_CLASS::cutTree(unsigned int maxiL) {
    if (height>maxiL) height=maxiL;
    BRANCH_CLASS* help=firstBranch;
    BRANCH_CLASS* prev=NULL;
    bool wykonaj=true;
    while (help!=NULL) {
        if (help->getHeight()>maxiL) {
            BRANCH_CLASS* usun=help;
            if (fruitsCount>=usun->getFruitsTotal())
                fruitsCount-=usun->getFruitsTotal();
            else
                fruitsCount=0;
            changeWeightsTotal(0, usun->getWeightsTotal());
            branchesTotal--;
            if (gardenRodzic!=NULL) {
                gardenRodzic->setFruitsTotal(0,usun->getFruitsTotal());
                gardenRodzic->setBranchesTotal(0,1);
                gardenRodzic->changeWeightsTotal(0,usun->getWeightsTotal());
            }
            if (prev==NULL) {
                firstBranch=help->getNextBranch();
            }
            else {
                prev->setNextBranch(help->getNextBranch());
            }
            help=help->getNextBranch();
            delete usun;
            wykonaj=false;
        }
        if (wykonaj) {
            prev=help;
            help=help->getNextBranch();
        }

    }
}
void TREE_CLASS::cloneBranch(BRANCH_CLASS* branch) {
    if (branch==NULL || firstBranch==NULL)
        return;
    BRANCH_CLASS* help=firstBranch;
    BRANCH_CLASS* prev=NULL;
    while (help!=NULL) {
        if (help->getLength()==0) {
            BRANCH_CLASS* clone=new BRANCH_CLASS(*branch);
            clone->setHeight(help->getHeight());
            clone->setTreeRodzic(this);
            clone->setNextBranch(help->getNextBranch());
            if (prev!=NULL)
                prev->setNextBranch(clone);
            else
                firstBranch=clone;
            setFruitsTotal(1,clone->getFruitsTotal());
            changeWeightsTotal(1,clone->getWeightsTotal());
            if (getGardenPointer()!=NULL) {
                getGardenPointer()->setFruitsTotal(1,clone->getFruitsTotal());
                getGardenPointer()->changeWeightsTotal(1,clone->getWeightsTotal());
            }
            delete help;
            return;
        }
        prev=help;
        help=help->getNextBranch();
    }
}
GARDEN_CLASS* TREE_CLASS::getGardenPointer() {
    return gardenRodzic;
}
BRANCH_CLASS* TREE_CLASS::getBranchPointer(unsigned int x) {
    BRANCH_CLASS* help=firstBranch;
    while (help!=NULL) {
        if (help->getHeight()==x) return help;
        help=help->getNextBranch();
    }
    return NULL;
}
//
void TREE_CLASS::setGardenPointer(GARDEN_CLASS* ptr) {
    gardenRodzic=ptr;
}
void TREE_CLASS::changeWeightsTotal(unsigned int c,unsigned int x) {
    if (c==0) {
        if (weightsTotal>x) weightsTotal-=x;
        else weightsTotal=0;
    }
    else if (c==1) {
        weightsTotal+=x;
    }
}
TREE_CLASS* TREE_CLASS::getNextTree() {
    return treeNext;
}
void TREE_CLASS::setNextTree(TREE_CLASS* x) {
    treeNext=x;
}
void TREE_CLASS::setFruitsTotal(unsigned int c,unsigned int x) {
    if (c==0) {
        if (fruitsCount>x) fruitsCount-=x;
        else fruitsCount=0;
    }
    else if (c==1) {
        fruitsCount+=x;
    }
}
void TREE_CLASS::setNumber(unsigned int n) {
    numberTotal=n;
}
void TREE_CLASS::setPrevTree(TREE_CLASS* ptr){
    treePrev=ptr;
}
TREE_CLASS* TREE_CLASS::getPrevTree() {
    return treePrev;
}
BRANCH_CLASS* TREE_CLASS::getFirstBranch() {
    return firstBranch;
}