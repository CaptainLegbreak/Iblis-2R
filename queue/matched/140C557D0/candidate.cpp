struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416A9EB0[]; // 0x00000001416A9EB0
struct sub_000000014060E770_Object;
sub_000000014060E770_Object* sub_000000014060E770(void* pMemory, void* pFirst, void* pSecond); // 0x000000014060e770

struct Object_140C557D0
{
    const void* pVtbl;
    char aBase[0x830 - 0x08];
    void* p830; void* p838; void* p840; void* p848; void* p850; void* p858; void* p860;
    int n868;
    char aPad86C[4];
    void* p870; void* p878; void* p880;
};

// 0x0000000140C557D0
Object_140C557D0* sub_0000000140C557D0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Alloc(0x888, 4);
    if (pMemory)
    {
        Object_140C557D0* pThis = (Object_140C557D0*)pMemory;
        sub_000000014060E770(pThis, pFirst, pSecond);
        pThis->pVtbl = g_00000001416A9EB0;
        pThis->n868 = 2;
        pThis->p830 = 0; pThis->p838 = 0; pThis->p840 = 0; pThis->p848 = 0;
        pThis->p850 = 0; pThis->p858 = 0; pThis->p860 = 0;
        pThis->p870 = 0; pThis->p878 = 0; pThis->p880 = 0;
        return pThis;
    }
    return nullptr;
}
