struct sub_140BABC10_Object
{
    char pad0[0x18];
    int nRefCount;
};

struct sub_140BABC10_Funcs
{
    void* pUnk0[4];
    void (*pfnRelease)(sub_140BABC10_Object* pObject);
};

extern sub_140BABC10_Funcs* g_0000000141DEB0E8;   // 0x0000000141DEB0E8
typedef void (*sub_140BABC10_FreeFunc)(void* pMemory);
extern sub_140BABC10_FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

// 0x0000000140BABC10
void sub_0000000140BABC10(sub_140BABC10_Object* pObject)
{
    if (--pObject->nRefCount == 0)
    {
        g_0000000141DEB0E8->pfnRelease(pObject);
        gpfn_0000000141997548(pObject);
    }
}
