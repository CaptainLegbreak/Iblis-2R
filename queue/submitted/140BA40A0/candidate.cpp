typedef void* (*sub_0000000140BA64F0_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140BA64F0_Alloc g_0000000141997AF8;   // 0x0000000141997AF8

struct sub_0000000140BA40A0_Object { char pad0[0x1B8]; void* pData; };

int sub_0000000140BA57E0(sub_0000000140BA40A0_Object* pObject, void* pArg);   // 0x0000000140BA57E0

// 0x0000000140BA40A0
int sub_0000000140BA40A0(sub_0000000140BA40A0_Object* pObject, void* pArg)
{
    pObject->pData = g_0000000141997AF8(1, 0x18);
    if (!pObject->pData)
        return 0x1B;
    return sub_0000000140BA57E0(pObject, pArg);
}
