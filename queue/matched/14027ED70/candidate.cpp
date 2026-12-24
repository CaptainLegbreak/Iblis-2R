struct Element_140211150
{
    char aData[0x58];

    ~Element_140211150();   // 0x0000000140211150
};

struct Owner_14027ED70
{
    Element_140211150 aFirst[3];        // 0x000
    Element_140211150 aSecond[3];       // 0x0F0

    ~Owner_14027ED70();
};

// Destroys both arrays of three elements, last member first and each array back to front.
// 0x000000014027ED70
Owner_14027ED70::~Owner_14027ED70()
{
}
