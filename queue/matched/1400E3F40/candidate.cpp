struct Unk1400E3F40Value
{
    char aData[8];                          // 0x00
    short n08;                              // 0x08
};

void sub_00000001400DC3E0(Unk1400E3F40Value tValue);   // 0x00000001400DC3E0

// 0x00000001400E3F40
void sub_00000001400E3F40(const Unk1400E3F40Value* pValue)
{
    sub_00000001400DC3E0(*pValue);
}
