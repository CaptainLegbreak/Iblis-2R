struct Element_14005CBF0
{
    char aData[0x28];

    ~Element_14005CBF0();   // 0x000000014005CBF0
};

struct Owner_140CB9AC0
{
    Element_14005CBF0 aFirst[16];        // 0x000
    void* p280;                          // 0x280
    Element_14005CBF0 aSecond[16];       // 0x288

    ~Owner_140CB9AC0();
};

// Destroys both arrays of sixteen elements, last member first and each array back to front.
// 0x0000000140CB9AC0
Owner_140CB9AC0::~Owner_140CB9AC0()
{
}
