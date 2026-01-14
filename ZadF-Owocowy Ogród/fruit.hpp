//Patrycja Jaworska
class BRANCH_CLASS;
class TREE_CLASS;
class GARDEN_CLASS;
class FRUIT_CLASS {
public:
    FRUIT_CLASS();
    FRUIT_CLASS(unsigned int dl, BRANCH_CLASS* parent);
    FRUIT_CLASS(const FRUIT_CLASS&);
    ~FRUIT_CLASS();
    unsigned int getLength();
    unsigned int getWeight();
    void growthFruit();
    void fadeFruit();
    void pluckFruit();
    BRANCH_CLASS* getBranchPointer();
    FRUIT_CLASS* getFruitNext();
    void setFruitNext(FRUIT_CLASS*);
    void setBranchRodzic(BRANCH_CLASS*);
private:
    unsigned int length;
    unsigned int weight;
    FRUIT_CLASS* fruitNext;
    BRANCH_CLASS* branchRodzic;
};