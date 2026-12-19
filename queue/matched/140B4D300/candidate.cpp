struct Key_140B4D300
{
    unsigned char aData[0x10];   // 0x00
};

struct Owner_140B4D300
{
    char pad_0000[0xd0];   // 0x00
    void* pTable;          // 0xd0
};

int sub_0000000140B5E210(void* pTable, Key_140B4D300* pKey);   // 0x0000000140B5E210
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0

// 0x0000000140B4D300
void sub_0000000140B4D300(Owner_140B4D300* pOwner, const Key_140B4D300* pKey)
{
    Key_140B4D300 tKey = *pKey;
    sub_0000000140B31BB0(sub_0000000140B5E210(pOwner->pTable, &tKey));
}
