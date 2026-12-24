// Rounds the 32-bit value at +0x04 of the second argument up to an even number and doubles it.

struct sub_0000000140E66860_Object
{
    char unk0x00[0x4];
    int nValue;                     // +0x04
};

// 0x0000000140E66860
int sub_0000000140E66860(void* pUnused, const sub_0000000140E66860_Object* pObject)
{
    return ((pObject->nValue + 1) & ~1) * 2;
}
