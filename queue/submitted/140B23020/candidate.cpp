// True when the 32-bit index at +0x20 has reached the 64-bit count at +0x10.

struct sub_0000000140B23020_Object
{
    char unk0x00[0x10];
    unsigned long long nCount;      // +0x10
    char unk0x18[0x8];
    unsigned int nIndex;            // +0x20
};

// 0x0000000140B23020
bool sub_0000000140B23020(const sub_0000000140B23020_Object* pObject)
{
    return pObject->nIndex >= pObject->nCount;
}
