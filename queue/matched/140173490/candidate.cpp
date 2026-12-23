
struct Inner_14016E920
{
    int nValue;                                      // +0x00
};

struct Value_14016E920
{
    char _unk0x00[0x10];
    Inner_14016E920* pInner;                         // +0x10
};

struct Node_14016E920
{
    Node_14016E920* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_14016E920* pValue;                         // +0x10
};

struct HashMap_14016E920
{
    unsigned long long nBuckets;                     // +0x00
    Node_14016E920** ppBuckets;                      // +0x08
};

// Looks the key up in a chained hash map (64-bit mix hash) and returns the value's inner int, or 0.
// sub_000000014016E920: its solved definition, kept as a call (noinline) so the compiler sees which registers it leaves alone, as the link-time build did.
// 0x000000014016E920
static __declspec(noinline) int sub_000000014016E920(HashMap_14016E920* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_14016E920** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_14016E920* pNode = *ppLink; pNode; pNode = pNode->pNext)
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern bool g_0000000141EDAEA0;   // 0x0000000141EDAEA0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDAFB8;   // 0x0000000141EDAFB8
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern unsigned short g_0000000141EDAEAC;   // 0x0000000141EDAEAC
struct Mode_140173490 { char unk0x00[0x1B]; unsigned char bExtended; char unk0x1C[4]; };
extern void* g_0000000141E148C8;   // 0x0000000141E148C8
extern int g_0000000141EDAEB8;   // 0x0000000141EDAEB8
struct Entry_140173490 { unsigned short nId; short unk0x02; int nType; Entry_140173490* pNext; };
struct List_140173490 { void* unk0x00; Entry_140173490* pFirst; };
struct List_1402E08A0;
extern List_1402E08A0* g_0000000141ED9E28;   // 0x0000000141ED9E28
struct HashMap_14016E920;
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void* sub_0000000140172100();   // 0x0000000140172100
bool sub_0000000140172B80(void*, void*, void*);   // 0x0000000140172B80
typedef void (*Callback_1401735E0)();
void sub_0000000140138340(void* pPanel, unsigned short nId, Callback_1401735E0 pfnCallback);   // 0x0000000140138340
void sub_0000000140138250(Callback_1401735E0 pfnCallback);   // 0x0000000140138250

inline unsigned short FindId_140173490(List_140173490* pList, int nIndex)
{
    int i = 0;
    for (Entry_140173490* p = pList->pFirst; p; p = p->pNext)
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
// 0x0000000140173490
bool sub_0000000140173490(void* pUnused)
{
    const unsigned long long nKey = 0xA3E4B0A1AD824BD4ull;
    int nMinimum = static_cast<Mode_140173490*>(g_0000000141E148C8)[g_0000000141EDAEB8].bExtended ? 2 : 3;
    if (sub_000000014016E920(reinterpret_cast<HashMap_14016E920*>((HashMap_14016E920*)g_0000000141EF6918), nKey) < nMinimum)
        return false;
    if (!sub_0000000140172100())
        return false;
    int nIndex = sub_000000014016E920(reinterpret_cast<HashMap_14016E920*>((HashMap_14016E920*)g_0000000141EF6918), nKey) - nMinimum;
    if (!g_0000000141ED9E28)
        return false;
    unsigned short nId = FindId_140173490(reinterpret_cast<List_140173490*>(g_0000000141ED9E28), nIndex);
    g_0000000141EDAEAC = nId;
    sub_0000000140138340(sub_0000000140172100(), nId, reinterpret_cast<void(*)()>(sub_0000000140172B80));
    g_0000000141EDAEA0 = true;
    sub_0000000140138250(reinterpret_cast<void(*)()>(sub_0000000140172B80));
    sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
    g_0000000141EDB0C0 = nullptr;
    unsigned long long nValue = 0;
    sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
    g_0000000141EDAFB8 = nullptr;
    return true;
}
