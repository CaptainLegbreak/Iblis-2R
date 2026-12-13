// True when the 32-bit value at +0x14 is 1.

struct sub_000000014132C120_Object
{
    char unk0x00[0x14];
    int nValue;                     // +0x14
};

// 0x000000014132C120
int sub_000000014132C120(sub_000000014132C120_Object* pObject)
{
    return pObject->nValue == 1;
}
