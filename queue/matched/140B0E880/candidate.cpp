// True when the 32-bit value at +0x0C is above the one at +0x10.

struct sub_0000000140B0E880_Object
{
    char unk0x00[0xC];
    int nValue;                     // +0x0C
    int nLimit;                     // +0x10
};

// 0x0000000140B0E880
bool sub_0000000140B0E880(sub_0000000140B0E880_Object* pObject)
{
    return pObject->nValue > pObject->nLimit;
}
