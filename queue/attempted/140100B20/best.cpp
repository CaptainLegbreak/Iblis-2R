struct Unk140100B20Value
{
    char aData[0x10];                       // 0x00
    short n10;                              // 0x10
};

typedef __unaligned Unk140100B20Value UnalignedValue;
void sub_00000001400C5C40(Unk140100B20Value tValue);   // 0x00000001400C5C40

// 0x0000000140100B20
void sub_0000000140100B20(const UnalignedValue* pValue)
{
    sub_00000001400C5C40(*pValue);
}
