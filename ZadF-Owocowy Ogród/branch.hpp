//Patrycja Jaworska
class TREE_CLASS;
class FRUIT_CLASS;
class BRANCH_CLASS {
public:
    BRANCH_CLASS();
    BRANCH_CLASS(unsigned int,TREE_CLASS*);
    BRANCH_CLASS(unsigned int);
    BRANCH_CLASS(BRANCH_CLASS&);
    ~BRANCH_CLASS();
    unsigned int getFruitsTotal();
    unsigned int getWeightsTotal();
    unsigned int getHeight();
    unsigned int getLength();
    void growthBranch();
    void fadeBranch();
    void harvestBranch(unsigned int);
    void cutBranch(unsigned int);
    FRUIT_CLASS *getFruitPointer(unsigned int);
    TREE_CLASS *getTreePointer();
    void changeWeightsTotal(unsigned int,unsigned int);
    void setFruitsTotal(unsigned int,unsigned int);
    BRANCH_CLASS* getNextBranch();
    void setNextBranch(BRANCH_CLASS*);
    void setTreeRodzic(TREE_CLASS*);
    void setHeight(unsigned int);
    FRUIT_CLASS* getFirstFruit();
private:
    unsigned int length;
    unsigned int height;
    unsigned int fruitsTotal;
    unsigned int weightsTotal;
    TREE_CLASS *treeRodzic;
    FRUIT_CLASS* firstFruit;
    BRANCH_CLASS* branchNext;

}