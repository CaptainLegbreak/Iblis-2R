struct Unk1401000F0Value
{
    char aData[8];                          // 0x00
    short n08;                              // 0x08
};

void sub_00000001400F82F0(Unk1401000F0Value tValue);   // 0x00000001400F82F0

// 0x00000001401000F0
void sub_00000001401000F0(const Unk1401000F0Value* pValue)
{
    sub_00000001400F82F0(*pValue);
}
