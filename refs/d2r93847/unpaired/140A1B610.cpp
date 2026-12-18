// The count at +0x10, plus one when the pointer at +0x18 is set.

struct sub_0000000140A1B610_Object
{
    char _unk0x00[0x10];
    unsigned long long nCount;                       // +0x10
    void* pExtra;                                    // +0x18
};

// 0x0000000140A1B610
unsigned long long sub_0000000140A1B610(const sub_0000000140A1B610_Object* pObject)
{
    if (pObject->pExtra)
    {
        return pObject->nCount + 1;
    }
    return pObject->nCount;
}
