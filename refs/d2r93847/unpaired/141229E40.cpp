// Calls the function pointer 0x143562A80 with the object's fields (+0x18, +0x20), the value the argument points to,
// +0x00, +0x08 and the address of +0x0C. Written from the disassembly.

struct sub_0000000141229E40_Self
{
    void* pData;                                     // +0x00
    int nSize;                                       // +0x08
    int nValue;                                      // +0x0C
    char _unk0x10[0x8];
    void* pFirst;                                    // +0x18
    void* pSecond;                                   // +0x20
};

typedef void (*sub_0000000141229E40_Func)(void* pFirst, void* pSecond, void* pArg, void* pData, int nSize, int* pValue);

extern sub_0000000141229E40_Func g_0000000143562A80;   // 0x0000000143562A80

// 0x0000000141229E40
void sub_0000000141229E40(sub_0000000141229E40_Self* pSelf, void** ppArg)
{
    g_0000000143562A80(pSelf->pFirst, pSelf->pSecond, *ppArg, pSelf->pData, pSelf->nSize, &pSelf->nValue);
}
