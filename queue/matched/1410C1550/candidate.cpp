struct Table_1410C0F20 { 
    void sub_00000001410C0F20();   // 0x00000001410C0F20
char aData[0x20]; };
struct Object_1410C1550
{
    Table_1410C0F20 tPart00;                 // 0x00
    Table_1410C0F20 tPart20;                 // 0x20
    Table_1410C0F20 tPart40;                 // 0x40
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

extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern const char g_000000014169B820[]; // 0x000000014169B820

// 0x00000001410C1550
void sub_00000001410C1550(void* pContext, Object_1410C1550* pObject)
{
    if (!pObject)
        return;
    (&pObject->tPart40)->sub_00000001410C0F20();
    (&pObject->tPart20)->sub_00000001410C0F20();
    (&pObject->tPart00)->sub_00000001410C0F20();
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    pAllocator->Free(pObject);
}
