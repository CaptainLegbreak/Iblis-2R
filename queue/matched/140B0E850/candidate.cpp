// True when the 32-bit value at +0x0C is below the one at +0x14.

struct sub_0000000140B0E850_Object
{
    char unk0x00[0xC];
    int nValue;                     // +0x0C
    char unk0x10[0x4];
    int nLimit;                     // +0x14
};

// 0x0000000140B0E850
bool sub_0000000140B0E850(sub_0000000140B0E850_Object* pObject)
{
    return pObject->nValue < pObject->nLimit;
}
