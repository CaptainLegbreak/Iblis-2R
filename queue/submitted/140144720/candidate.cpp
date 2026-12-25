
struct Inner_1401406C0
{
    int nValue;                                      // +0x00
};

struct Value_1401406C0
{
    char _unk0x00[0x10];
    Inner_1401406C0* pInner;                         // +0x10
};

struct Node_1401406C0
{
    Node_1401406C0* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_1401406C0* pValue;                         // +0x10
};

struct HashMap_1401406C0
{
    unsigned long long nBuckets;                     // +0x00
    Node_1401406C0** ppBuckets;                      // +0x08
};

// Looks the key up in a chained hash map (64-bit mix hash) and returns the value's inner int, or 0.
// sub_00000001401406C0: its solved definition, kept as a call (noinline) so the compiler sees which registers it leaves alone, as the link-time build did.
// 0x00000001401406C0
static __declspec(noinline) int sub_00000001401406C0(HashMap_1401406C0* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_1401406C0** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_1401406C0* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }

    if (!*ppLink)
        return 0;
    return (*ppLink)->pValue->pInner->nValue;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBD48;   // 0x0000000141DEBD48
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern unsigned short g_0000000141DEBC3C;   // 0x0000000141DEBC3C
struct Mode_140144720 { char unk0x00[0x1B]; unsigned char bExtended; char unk0x1C[4]; };
extern void* g_0000000141D25648;   // 0x0000000141D25648
extern int g_0000000141DEBC48;   // 0x0000000141DEBC48
struct Entry_140144720 { unsigned short nId; short unk0x02; int nType; Entry_140144720* pNext; };
struct List_140144720 { void* unk0x00; Entry_140144720* pFirst; };
struct List_140296930;
extern List_140296930* g_0000000141DEAB88;   // 0x0000000141DEAB88
struct HashMap_1401406C0;
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs its callers' view: the map, a value it never reads, and the value
bool sub_0000000140143DA0(void*, void*, void*);   // 0x0000000140143DA0
typedef void (*Callback_1401448C0)();
struct Unit;
struct UnitHashTable_140067470
{
    Unit* apBuckets[0x80];                  // 0x000
};
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is the old build's
extern UnitHashTable_140067470 g_0000000141DCF310[6];   // 0x0000000141DCF310
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
void sub_0000000140115DC0(void* pPanel, unsigned short nId, Callback_1401448C0 pfnCallback);   // 0x0000000140115DC0

inline Unit* GetUnit(int nId, int nType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nType], nId & 0x7F, nId, nType);
}
inline Unit* GetPanelUnit()
{
    return g_0000000141DEBCF0 ? GetUnit(g_0000000141DEBCEC, 1) : nullptr;
}

inline unsigned short FindId_140144720(List_140144720* pList, int nIndex)
{
    int i = 0;
    for (Entry_140144720* p = pList->pFirst; p; p = p->pNext)
    {
        if (p->nType == 2)
        {
            if (i == nIndex)
                return p->nId;
            ++i;
        }
    }
    return 0xE8C;
}

// Opens the panel for the entry chosen by a stored counter (counted past the minimum for the mode) among the type-2
// entries, or the default panel 0xE8C; returns whether it opened.
// 0x0000000140144720
bool sub_0000000140144720(void* pUnused)
{
    const unsigned long long nKey = 0xA3E4B0A1AD824BD4ull;
    int nMinimum = static_cast<Mode_140144720*>(g_0000000141D25648)[g_0000000141DEBC48].bExtended ? 2 : 3;
    if (sub_00000001401406C0(reinterpret_cast<HashMap_1401406C0*>((HashMap_1401406C0*)g_0000000141E076B0), nKey) < nMinimum)
        return false;
    if (!GetPanelUnit())
        return false;
    int nIndex = sub_00000001401406C0(reinterpret_cast<HashMap_1401406C0*>((HashMap_1401406C0*)g_0000000141E076B0), nKey) - nMinimum;
    if (!g_0000000141DEAB88)
        return false;
    unsigned short nId = FindId_140144720(reinterpret_cast<List_140144720*>(g_0000000141DEAB88), nIndex);
    g_0000000141DEBC3C = nId;
    sub_0000000140115DC0(GetPanelUnit(), nId, reinterpret_cast<void(*)()>(sub_0000000140143DA0));
    g_0000000141DEBC30 = true;
    sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
    g_0000000141DEBE58 = nullptr;
    unsigned long long nValue = 0;
    sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
    g_0000000141DEBD48 = nullptr;
    return true;
}
