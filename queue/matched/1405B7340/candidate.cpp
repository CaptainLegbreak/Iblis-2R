struct OwnedPtr_1405B7340
{
    void* p;

    OwnedPtr_1405B7340(OwnedPtr_1405B7340&& tOther) : p(tOther.p)
    {
        tOther.p = nullptr;
    }
};

struct Pair_1405B7340
{
    float x;
    float y;
};

struct Part_1405B7340
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    Pair_1405B7340 t10;                 // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
    int n24;                            // 0x24
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    void* p40;                          // 0x40
    OwnedPtr_1405B7340 tOwned;          // 0x48
};

struct Block_1405B7340
{
    float a[4];
};

struct Object_1405B7340
{
    int n00;                            // 0x00
    Part_1405B7340 tFirst;              // 0x08
    Part_1405B7340 tSecond;             // 0x58
    Block_1405B7340 tBlock;             // 0xA8
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC

    Object_1405B7340(Object_1405B7340&& tOther);
};

// 0x00000001405B7340
Object_1405B7340::Object_1405B7340(Object_1405B7340&& tOther) = default;
