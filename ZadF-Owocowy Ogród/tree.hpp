//Patrycja Jaworska
class BRANCH_CLASS;
class FRUIT_CLASS;
class GARDEN_CLASS;
class TREE_CLASS {
public:
    TREE_CLASS();
    TREE_CLASS(TREE_CLASS&);
    ~TREE_CLASS();
    unsigned int getBranchesTotal();
    unsigned int getFruitsTotal();
    unsigned int getWeightsTotal();
    unsigned int getNumber();
    unsigned int getHeight();
    void growthTree();
    void fadeTree();
    void harvestTree(unsigned int);
    void cutTree(unsigned int);
    void cloneBranch(BRANCH_CLASS*);
    GARDEN_CLASS* getGardenPointer();
    BRANCH_CLASS* getBranchPointer(unsigned int);
    void changeWeightsTotal(unsigned int ,unsigned int);
    BRANCH_CLASS* getNextBranch();
    TREE_CLASS* getNextTree();
    void setNextTree(TREE_CLASS*);
    void setFruitsTotal(unsigned int ,unsigned int);
    void setNumber(unsigned int);
    void setGardenPointer(GARDEN_CLASS* ptr);
    void setPrevTree(TREE_CLASS*);
    TREE_CLASS* getPrevTree();
    BRANCH_CLASS* getFirstBranch();
    void setPrevId(TREE_CLASS*);
    void setNextId(TREE_CLASS*);
    TREE_CLASS* getPrevId();
    TREE_CLASS* getNextId();
private:
    unsigned int fruitsCount;
    unsigned int length;
    unsigned int height;
    unsigned int weightsTotal;
    unsigned int branchesTotal;
    unsigned numberTotal;
    GARDEN_CLASS* gardenRodzic;
    BRANCH_CLASS* firstBranch;
    TREE_CLASS* treeNext;
    TREE_CLASS* treePrev;
}