unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
struct Message_1411B76C0;
Message_1411B76C0* sub_00000001411B76C0(Message_1411B76C0* pThis, void* pArena);   // 0x00000001411B76C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD610[];   // 0x00000001417BD610

struct Bound_1410ED000
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    char tBody[0x60];                       // 0x28
    unsigned long long nTail;               // 0x88
};
struct Source1410ED000
{
    unsigned long long nId;                 // 0x00
    Bound_1410ED000 tBound;                 // 0x08
};
struct Event1410ED000
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410ED000 tBound;                 // 0x10
};

__forceinline void CopyBound_1410ED000(Bound_1410ED000* pTo, const Bound_1410ED000* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    sub_00000001411B76C0((Message_1411B76C0*)pTo->tBody, (void*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Constructor from the message: copies the id, then the bound count, body and tail, then sets the final vtable.
// 0x00000001410ED000
Event1410ED000* sub_00000001410ED000(Event1410ED000* pEvent, const Source1410ED000* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410ED000(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BD610;
    return pEvent;
}
