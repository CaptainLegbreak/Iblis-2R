typedef void* (*sub_0000000140B2C580_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140B2C580_Alloc g_00000001418A92D8;   // 0x00000001418A92D8

struct sub_0000000140B2C580_Object
{
    char unk0x00[0x1B8];    // +0x00
    void* pState;           // +0x1B8
};

// 0x0000000140B2C580
int sub_0000000140B2C580(sub_0000000140B2C580_Object* pObject)
{
    void* pState = g_00000001418A92D8(1, 0x18);
    pObject->pState = pState;
    return pState == nullptr ? 0x1B : 0;
}
