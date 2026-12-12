typedef void* (*sub_0000000140BA64F0_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140BA64F0_Alloc g_0000000141997AF8;   // 0x0000000141997AF8

struct sub_0000000140BA64F0_Object
{
    char unk0x00[0x1B8];    // +0x00
    void* pState;           // +0x1B8
};

// 0x0000000140BA64F0
int sub_0000000140BA64F0(sub_0000000140BA64F0_Object* pObject)
{
    void* pState = g_0000000141997AF8(1, 0x18);
    pObject->pState = pState;
    return pState == nullptr ? 0x1B : 0;
}
