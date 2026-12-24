struct Key_140AD33A0
{
    unsigned char aData[0x10];   // 0x00
};

struct Owner_140AD33A0
{
    char pad_0000[0xd0];   // 0x00
    void* pTable;          // 0xd0
};

int sub_0000000140AE42B0(void* pTable, Key_140AD33A0* pKey);   // 0x0000000140AE42B0
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0

// 0x0000000140AD33A0
void sub_0000000140AD33A0(Owner_140AD33A0* pOwner, const Key_140AD33A0* pKey)
{
    Key_140AD33A0 tKey = *pKey;
    sub_0000000140AB7BF0(sub_0000000140AE42B0(pOwner->pTable, &tKey));
}
