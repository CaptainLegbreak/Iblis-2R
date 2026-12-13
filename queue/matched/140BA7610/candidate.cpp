typedef void* (*sub_0000000140BA64F0_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140BA64F0_Alloc g_0000000141997AF8;   // 0x0000000141997AF8

struct Object_0000000140BA7610 { char pad0[0x1B8]; void* pData; };

// 0x0000000140BA7610
int sub_0000000140BA7610(Object_0000000140BA7610* pObject)
{
    void* pData = g_0000000141997AF8(1, 0x28);
    if (!pData)
    {
        return 0x1B;
    }
    pObject->pData = pData;
    return 0;
}
