// The address of element nIndex of a 32-bit array whose pointer the object keeps first.

struct sub_0000000141400D00_Object
{
    int* pData;                     // +0x00
};

// 0x0000000141400D00
int* sub_0000000141400D00(sub_0000000141400D00_Object* pObject, unsigned long long nIndex)
{
    return pObject->pData + nIndex;
}
