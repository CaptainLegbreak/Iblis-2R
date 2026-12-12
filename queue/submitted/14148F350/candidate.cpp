// The address of element nIndex of a 32-bit array whose pointer the object keeps first.

struct sub_000000014148F350_Object
{
    int* pData;                     // +0x00
};

// 0x000000014148F350
int* sub_000000014148F350(sub_000000014148F350_Object* pObject, unsigned long long nIndex)
{
    return pObject->pData + nIndex;
}
