struct Element_1402C81D0
{
    char aData[0x50];

    ~Element_1402C81D0();   // 0x00000001402C81D0
};

struct Owner_1402C8210
{
    Element_1402C81D0 aFirst[3];        // 0x000
    Element_1402C81D0 aSecond[3];       // 0x0F0

    ~Owner_1402C8210();
};

// Destroys both arrays of three elements, last member first and each array back to front.
// 0x00000001402C8210
Owner_1402C8210::~Owner_1402C8210()
{
}
