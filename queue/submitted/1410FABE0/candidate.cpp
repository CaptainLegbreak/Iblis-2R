extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern void* g_00000001417BDE90[];   // 0x00000001417BDE90

struct Message_0000000141224340; // 0x0000000141224340
struct Value_141224340
{
    void** pVtable;                         // 0x00
    void* pData;                            // 0x08
    volatile int nFlags;                    // 0x10  volatile keeps the retail store order: the tag is written before the flags
    int nFirst;                             // 0x14
    int nSecond;                            // 0x18
    int nThird;                             // 0x1C
    volatile unsigned int nTag;             // 0x20  'SUne'
};
struct Message_0000000141224340
{
    void MergeFrom(const Message_0000000141224340& from); // 0x0000000141224340
};


struct Bound_1410FABE0
{
    unsigned long long nId;                 // 0x00
    unsigned long long nKey;                // 0x08
    Value_141224340 tValue;                 // 0x10
    void* pTail;                            // 0x38
};
struct Event1410FABE0
{
    void** pVTable;                         // 0x00
    Bound_1410FABE0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410FABE0(Bound_1410FABE0* pTo, const Bound_1410FABE0* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->nKey = pFrom->nKey;
    Value_141224340* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E0FB0;
    pValue->pData = nullptr;
    pValue->nFirst = 0;
    pValue->nSecond = 0;
    pValue->nThird = 0;
    pValue->nTag = 0x656E5553;
    pValue->nFlags = 0;
    reinterpret_cast<Message_0000000141224340*>(pValue)->MergeFrom(*reinterpret_cast<const Message_0000000141224340*>(&pFrom->tValue));
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id and key, the held value (starting empty with its tag) and a pointer, then sets the final vtable.
// 0x00000001410FABE0
Event1410FABE0* sub_00000001410FABE0(Event1410FABE0* pEvent, const Bound_1410FABE0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_1410FABE0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BDE90;
    return pEvent;
}
