// Packs the 32-bit value at +0x0C shifted left by one with whether the value at +0x18 is set in the low bit.

struct sub_0000000140AF2C40_Object
{
    char unk0x00[0xC];
    int nValue;                     // +0x0C
    char unk0x10[0x8];
    int nFlag;                      // +0x18
};

// 0x0000000140AF2C40
int sub_0000000140AF2C40(const sub_0000000140AF2C40_Object* pObject)
{
    unsigned int nResult = pObject->nValue << 1;
    if (pObject->nFlag != 0)
    {
        nResult |= 1;
    }
    return nResult;
}
