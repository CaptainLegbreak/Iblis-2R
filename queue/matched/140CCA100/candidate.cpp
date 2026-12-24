struct Rec
{
    void* p0; void* p8; void* p10; void* p18; void* p20; void* p28; void* p30; void* p38;
    bool a; bool b;
};
Rec* sub_0000000140CC9F40(Rec* pElem); // 0x0000000140cc9f40
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416B1F90[]; // 0x00000001416b1f90
void* Object_1405FEA10(void*, void*, void*); // 0x00000001405fea10
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Object
{
    const void* pVtbl;
    char base[0x168 - 0x08];
    void* p168;
    void* p170;
    void* p178;
    void* p180;
    Rec aStrings[3];
    bool b260;
};
struct Factory
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long, unsigned);
};

// 0x0000000140CCA100
Object* sub_0000000140CCA100(void*, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Factory*>((char*)&g_0000000141998D18)->Allocate(0x268, 4);
    if (pMemory)
    {
        Object* pThis = (Object*)pMemory;
        Object_1405FEA10(pThis, pFirst, pSecond);
        pThis->pVtbl = g_00000001416B1F90;
        memset(&pThis->p168, 0, 0x20);
        Rec* p = pThis->aStrings;
        for (unsigned long long i = 3; i != 0; --i, ++p) sub_0000000140CC9F40(p);
        pThis->b260 = false;
        return pThis;
    }
    return nullptr;
}
