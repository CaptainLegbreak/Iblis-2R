struct Element_141064A40
{
    char aData[0x10];

    ~Element_141064A40();   // 0x000000014005F410
};

struct Owner_141064A40
{
    char unk0x00[0x58];
    Element_141064A40 aFirst[10];       // 0x058
    Element_141064A40 aSecond[10];      // 0x0F8

    ~Owner_141064A40();
};

// Destroys both arrays of ten elements, last member first and each array back to front.
// 0x0000000141064A40
Owner_141064A40::~Owner_141064A40()
{
}
