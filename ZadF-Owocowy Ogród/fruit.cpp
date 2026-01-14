//Patrycja Jaworska
#include "branch.hpp"
#include "fruit.hpp"
#include "tree.hpp"
#include "garden.hpp"
#include <cstdlib>

FRUIT_CLASS::FRUIT_CLASS(){
    length=0;
    weight=0;
    fruitNext=NULL;
    branchRodzic=NULL;
}
FRUIT_CLASS::FRUIT_CLASS(unsigned int dl, BRANCH_CLASS *parent) {
    length=dl;
    branchRodzic=parent;
    weight=0;
    fruitNext=NULL;
}
FRUIT_CLASS::FRUIT_CLASS(const FRUIT_CLASS& copy) {
    length=copy.length;
    weight=copy.weight;
    branchRodzic=NULL;
    fruitNext=NULL;
}
FRUIT_CLASS::~FRUIT_CLASS() {
    fruitNext=NULL;
    branchRodzic=NULL;
}

unsigned int FRUIT_CLASS::getLength() {
    return length;
}
unsigned int FRUIT_CLASS::getWeight() {
    return weight;
}
void FRUIT_CLASS::growthFruit() {
    weight++;
    if (branchRodzic!=NULL) {
        branchRodzic->changeWeightsTotal(1,1);
        if (branchRodzic->getTreePointer()!=NULL) {
            branchRodzic->getTreePointer()->changeWeightsTotal(1,1);
            if (branchRodzic->getTreePointer()->getGardenPointer()!=NULL) {
                branchRodzic->getTreePointer()->getGardenPointer()->changeWeightsTotal(1,1);
            }
        }
    }
}
void FRUIT_CLASS::fadeFruit(){
    if (weight>0) weight-=1;
    if (branchRodzic!=NULL ) {
        branchRodzic->changeWeightsTotal(0,1);
        if (branchRodzic->getTreePointer()!=NULL) {
            branchRodzic->getTreePointer()->changeWeightsTotal(0,1);
            if (branchRodzic->getTreePointer()->getGardenPointer()!=NULL) {
                branchRodzic->getTreePointer()->getGardenPointer()->changeWeightsTotal(0,1);
            }
        }
    }
}
void FRUIT_CLASS::pluckFruit() {
    if (branchRodzic!=NULL && weight>0) {
        branchRodzic->changeWeightsTotal(0,weight);
        if (branchRodzic->getTreePointer()!=NULL) {
            branchRodzic->getTreePointer()->changeWeightsTotal(0,weight);
            if (branchRodzic->getTreePointer()->getGardenPointer()!=NULL) {
                branchRodzic->getTreePointer()->getGardenPointer()->changeWeightsTotal(0,weight);
            }
        }
    }
    weight=0;
}
BRANCH_CLASS *FRUIT_CLASS::getBranchPointer() {
    return branchRodzic;
}
FRUIT_CLASS* FRUIT_CLASS::getFruitNext() {
    return fruitNext;
}
void FRUIT_CLASS::setFruitNext(FRUIT_CLASS *x) {
    fruitNext=x;
}
void FRUIT_CLASS::setBranchRodzic(BRANCH_CLASS *branch_rodzic) {
    branchRodzic=branch_rodzic;
}