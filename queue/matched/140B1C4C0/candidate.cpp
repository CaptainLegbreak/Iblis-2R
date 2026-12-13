// Copies the pointer at +0x10 to the output and returns the 32-bit value at +0x1C.

struct sub_0000000140B1C4C0_Object
{
    char unk0x00[0x10];
    void* pValue;                   // +0x10
    char unk0x18[0x4];
    int nCount;                     // +0x1C
};

// 0x0000000140B1C4C0
int sub_0000000140B1C4C0(const sub_0000000140B1C4C0_Object* pObject, void** ppValue)
{
    *ppValue = pObject->pValue;
    return pObject->nCount;
}
