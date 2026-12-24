typedef void* (*sub_0000000140B2C580_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140B2C580_Alloc g_00000001418A92D8;   // 0x00000001418A92D8

struct sub_0000000140B2A130_Object { char pad0[0x1B8]; void* pData; };

int sub_0000000140B2B870(sub_0000000140B2A130_Object* pObject, void* pArg);   // 0x0000000140B2B870

// 0x0000000140B2A130
int sub_0000000140B2A130(sub_0000000140B2A130_Object* pObject, void* pArg)
{
    pObject->pData = g_00000001418A92D8(1, 0x18);
    if (!pObject->pData)
        return 0x1B;
    return sub_0000000140B2B870(pObject, pArg);
}
