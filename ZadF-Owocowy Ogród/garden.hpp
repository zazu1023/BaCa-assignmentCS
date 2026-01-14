//Patrycja Jaworska
class BRANCH_CLASS;
class FRUIT_CLASS;
class TREE_CLASS;
class GARDEN_CLASS {
public:
    GARDEN_CLASS();
    ~GARDEN_CLASS();
    unsigned int getTreesTotal();
    unsigned int getBranchesTotal();
    unsigned int getFruitsTotal();
    unsigned int getWeightsTotal();
    void plantTree();
    void extractTree(unsigned int);
    void growthGarden();
    void fadeGarden();
    void harvestGarden(unsigned int);
    TREE_CLASS* getTreePointer(unsigned int);
    void cloneTree(unsigned int);
    void changeWeightsTotal(unsigned int ,unsigned int);
    void setFruitsTotal(unsigned int,unsigned int);
    void setBranchesTotal(unsigned int,unsigned int);
    TREE_CLASS* getFirstTree();
    TREE_CLASS* getLastTree();
    TREE_CLASS* getFirstId();
private:
    unsigned int treesTotal;
    unsigned int branchesTotal;
    unsigned int fruitsTotal;
    unsigned int weightsTotal;
    TREE_CLASS* firstTree;
    TREE_CLASS* lastTree;
    TREE_CLASS* firstId;
}