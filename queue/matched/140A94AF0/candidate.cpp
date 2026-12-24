// True when the 32-bit value at +0x0C is above the one at +0x10.

struct sub_0000000140A94AF0_Object
{
    char unk0x00[0xC];
    int nValue;                     // +0x0C
    int nLimit;                     // +0x10
};

// 0x0000000140A94AF0
bool sub_0000000140A94AF0(sub_0000000140A94AF0_Object* pObject)
{
    return pObject->nValue > pObject->nLimit;
}
