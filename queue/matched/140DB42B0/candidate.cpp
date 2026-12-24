// Stores the referenced 32-bit value at +0x1A8 and returns 0.

struct sub_0000000140DB42B0_Object
{
    char unk0x000[0x1A8];
    int nValue;                     // +0x1A8
};

// 0x0000000140DB42B0
int sub_0000000140DB42B0(sub_0000000140DB42B0_Object* pObject, const int& nValue)
{
    pObject->nValue = nValue;
    return 0;
}
