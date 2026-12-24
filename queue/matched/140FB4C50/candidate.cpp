// Passes the pointer at +0x00 and the 32-bit value at +0x08 to sub_0000000140795020.

struct sub_0000000140FB4C50_Object
{
    void* pValue;                   // +0x00
    int nValue;                     // +0x08
};

void sub_0000000140795020(int* pValues, unsigned int nCount);   // 0x0000000140795020

// 0x0000000140FB4C50
void sub_0000000140FB4C50(const sub_0000000140FB4C50_Object* pObject)
{
    return sub_0000000140795020((int*)pObject->pValue, pObject->nValue);
}
