struct Element_140FE0770
{
    char aData[0x10];

    ~Element_140FE0770();   // 0x0000000140063C80
};

struct Owner_140FE0770
{
    char unk0x00[0x58];
    Element_140FE0770 aFirst[10];       // 0x058
    Element_140FE0770 aSecond[10];      // 0x0F8

    ~Owner_140FE0770();
};

// Destroys both arrays of ten elements, last member first and each array back to front.
// 0x0000000140FE0770
Owner_140FE0770::~Owner_140FE0770()
{
}
