struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141797230[]; // 0x0000000141797230
struct sub_000000014067E100_Object;
sub_000000014067E100_Object* sub_000000014067E100(void* pMemory, void* pFirst, void* pSecond); // 0x000000014067e100

struct Object_140CD0850
{
    const void* pVtbl;
    char aBase[0x830 - 0x08];
    void* p830; void* p838; void* p840; void* p848; void* p850; void* p858; void* p860;
    int n868;
    char aPad86C[4];
    void* p870; void* p878; void* p880;
};

// 0x0000000140CD0850
Object_140CD0850* sub_0000000140CD0850(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Alloc(0x888, 4);
    if (pMemory)
    {
        Object_140CD0850* pThis = (Object_140CD0850*)pMemory;
        sub_000000014067E100(pThis, pFirst, pSecond);
        pThis->pVtbl = g_0000000141797230;
        pThis->n868 = 2;
        pThis->p830 = 0; pThis->p838 = 0; pThis->p840 = 0; pThis->p848 = 0;
        pThis->p850 = 0; pThis->p858 = 0; pThis->p860 = 0;
        pThis->p870 = 0; pThis->p878 = 0; pThis->p880 = 0;
        return pThis;
    }
    return nullptr;
}
