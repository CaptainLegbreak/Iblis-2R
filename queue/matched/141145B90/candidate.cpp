struct Part_141145B90 { char aData[0x20]; };
struct Object_141145B90
{
    Part_141145B90 tPart00;                 // 0x00
    Part_141145B90 tPart20;                 // 0x20
    Part_141145B90 tPart40;                 // 0x40
};

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator { const void* pVtbl; };

extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
void sub_0000000141145560(Part_141145B90* pPart); // 0x0000000141145560

// 0x0000000141145B90
void sub_0000000141145B90(void* pContext, Object_141145B90* pObject)
{
    if (!pObject)
        return;
    sub_0000000141145560(&pObject->tPart40);
    sub_0000000141145560(&pObject->tPart20);
    sub_0000000141145560(&pObject->tPart00);
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = (IAllocator*)&g_0000000141F2E6B8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
    }
    pAllocator->Free(pObject);
}
