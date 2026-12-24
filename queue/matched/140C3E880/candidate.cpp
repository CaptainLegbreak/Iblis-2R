struct Element_14005CC00
{
    char aData[0x28];

    ~Element_14005CC00();   // 0x000000014005CC00
};

struct Owner_140C3E880
{
    Element_14005CC00 aFirst[16];        // 0x000
    void* p280;                          // 0x280
    Element_14005CC00 aSecond[16];       // 0x288

    ~Owner_140C3E880();
};

// Destroys both arrays of sixteen elements, last member first and each array back to front.
// 0x0000000140C3E880
Owner_140C3E880::~Owner_140C3E880()
{
}
