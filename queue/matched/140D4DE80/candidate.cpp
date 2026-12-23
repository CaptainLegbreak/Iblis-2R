struct Rec
{
    void* p0; void* p8; void* p10; void* p18; void* p20; void* p28; void* p30; void* p38;
    bool a; bool b;
};
Rec* sub_0000000140D4DCC0(Rec* pElem); // 0x0000000140d4dcc0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179F588[]; // 0x000000014179f588
void* Object_14066E350(void*, void*, void*); // 0x000000014066e350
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

// 0x0000000140D4DE80
Object* sub_0000000140D4DE80(void*, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Factory*>((char*)&g_0000000141A87F18)->Allocate(0x268, 4);
    if (pMemory)
    {
        Object* pThis = (Object*)pMemory;
        Object_14066E350(pThis, pFirst, pSecond);
        pThis->pVtbl = g_000000014179F588;
        memset(&pThis->p168, 0, 0x20);
        Rec* p = pThis->aStrings;
        for (unsigned long long i = 3; i != 0; --i, ++p) sub_0000000140D4DCC0(p);
        pThis->b260 = false;
        return pThis;
    }
    return nullptr;
}
