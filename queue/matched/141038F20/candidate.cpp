// Passes the pointer at +0x00 and the 32-bit value at +0x08 to sub_0000000140806140.

struct sub_0000000141038F20_Object
{
    void* pValue;                   // +0x00
    int nValue;                     // +0x08
};

void sub_0000000140806140(int* pValues, unsigned int nCount);   // 0x0000000140806140

// 0x0000000141038F20
void sub_0000000141038F20(const sub_0000000141038F20_Object* pObject)
{
    return sub_0000000140806140((int*)pObject->pValue, pObject->nValue);
}
