struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF950[];   // 0x00000001417BF950

struct Stored_141119790 { virtual void Destroy(int bDelete); };

struct Body_141119790
{
    unsigned long long nValue;          // 0x00
    char unk0x08[0x28 - 0x08];
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};
struct Source_141119790
{
    unsigned long long nId;             // 0x00
    Body_141119790 tBody;               // 0x08
};
struct Event_141119790
{
    void** pVTable;                     // 0x00
    unsigned long long nId;             // 0x08
    Body_141119790 tBody;               // 0x10
};

struct Holder_141119790
{
    unsigned long long nValue;
};

// 0x0000000141119790
Holder_141119790* sub_0000000141119790(Holder_141119790* self, Source_141119790* pSource)
{
    self->nValue = 1;
    Event_141119790* pEvent = static_cast<Event_141119790*>(sub_0000000140BB4BD0()->Alloc(sizeof(Event_141119790), 0x10));
    if (static_cast<void*>(pEvent) != static_cast<void*>(self))
        self->nValue = reinterpret_cast<unsigned long long>(pEvent) | 1;
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    Body_141119790* pFrom = &pSource->tBody;
    pEvent->tBody.nValue = 1;
    sub_000000014008F8C0(&pEvent->tBody.nValue, &pFrom->nValue);
    pEvent->tBody.p28 = pFrom->p28;
    pEvent->tBody.p30 = pFrom->p30;
    pEvent->pVTable = g_00000001417BF950;
    Tagged14005F1C0* pTagged = reinterpret_cast<Tagged14005F1C0*>(pFrom);
    Stored_141119790* pStored = pTagged->bHeap ? reinterpret_cast<Stored_141119790*>(pTagged->nValue & ~1ull)
                                               : reinterpret_cast<Stored_141119790*>(pTagged);
    if (pStored)
    {
        pStored->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
    return self;
}
