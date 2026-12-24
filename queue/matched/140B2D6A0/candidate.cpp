typedef void* (*sub_0000000140B2C580_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140B2C580_Alloc g_00000001418A92D8;   // 0x00000001418A92D8

struct Object_0000000140B2D6A0 { char pad0[0x1B8]; void* pData; };

// 0x0000000140B2D6A0
int sub_0000000140B2D6A0(Object_0000000140B2D6A0* pObject)
{
    void* pData = g_00000001418A92D8(1, 0x28);
    if (!pData)
    {
        return 0x1B;
    }
    pObject->pData = pData;
    return 0;
}
