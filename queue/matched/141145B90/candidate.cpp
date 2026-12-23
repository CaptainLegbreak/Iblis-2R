struct Table_141145560 { 
    void sub_0000000141145560();   // 0x0000000141145560
char aData[0x20]; };
struct Object_141145B90
{
    Table_141145560 tPart00;                 // 0x00
    Table_141145560 tPart20;                 // 0x20
    Table_141145560 tPart40;                 // 0x40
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

extern IAllocator* g_pAllocator; // 0x0000000141F2E780
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8

// 0x0000000141145B90
void sub_0000000141145B90(void* pContext, Object_141145B90* pObject)
{
    if (!pObject)
        return;
    (&pObject->tPart40)->sub_0000000141145560();
    (&pObject->tPart20)->sub_0000000141145560();
    (&pObject->tPart00)->sub_0000000141145560();
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    pAllocator->Free(pObject);
}
