struct sub_140B31CA0_Object
{
    char pad0[0x18];
    int nRefCount;
};

struct sub_140B31CA0_Funcs
{
    void* pUnk0[4];
    void (*pfnRelease)(sub_140B31CA0_Object* pObject);
};

extern sub_140B31CA0_Funcs* g_0000000141CFBEB8;   // 0x0000000141CFBEB8
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

// 0x0000000140B31CA0
void sub_0000000140B31CA0(sub_140B31CA0_Object* pObject)
{
    if (--pObject->nRefCount == 0)
    {
        g_0000000141CFBEB8->pfnRelease(pObject);
        gpfn_00000001418A86E8(pObject);
    }
}
