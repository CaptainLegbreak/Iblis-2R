// a vertex layout by its description's hash, made the first time it is asked for

// What the vertex buffers hold: a stride, a step rate and the attributes.
struct Key_1409EEA70
{
    unsigned int nStride;                   // 0x00
    unsigned char nStepRate;                // 0x04
    unsigned int nAttributes;               // 0x08
};
struct Result_140867D20
{
    bool bFailed;                           // 0x00
    int nCode;                              // 0x04

    Result_140867D20(const Result_140867D20& t) : bFailed(t.bFailed) {}
};
struct Interface_141C1C470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual Result_140867D20 Create(const Key_1409EEA70* pDescription, void** ppObject);   // 0x3B8
};
extern Interface_141C1C470* g_0000000141C1C470;   // 0x0000000141C1C470

unsigned long long sub_00000001409EEA70(const Key_1409EEA70& tKey);   // 0x00000001409EEA70
void sub_0000000140B57020(const char* szFile, int nLine, const char* szFunction, int nLevel, const char* szFormat, ...);   // 0x0000000140B57020

inline void* operator new(unsigned long long, void* p) { return p; }

struct Entry_140867D20
{
    unsigned long long nHash;               // 0x00
    void* pObject;                          // 0x08

    Entry_140867D20() : nHash(0), pObject(nullptr) {}
};
struct Span_140867D20
{
    Entry_140867D20* pData;
    unsigned long long nSize;
};
__forceinline Entry_140867D20* LowerIn(Span_140867D20 t, unsigned long long nHash)
{
    Entry_140867D20* pFirst = t.pData;
    Entry_140867D20* pLast = &t.pData[t.nSize];
    while (pFirst != pLast)
    {
        Entry_140867D20* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nHash < nHash)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}
__forceinline Entry_140867D20* FindIn(Span_140867D20 t, unsigned long long nHash)
{
    Entry_140867D20* pEnd = &t.pData[t.nSize];
    Entry_140867D20* pFirst = LowerIn(t, nHash);
    if (pFirst != pEnd)
        pFirst = nHash >= pFirst->nHash ? pFirst : pEnd;
    return pFirst;
}

// Where a gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_140867D20
{
    Entry_140867D20* pFirst;
    Entry_140867D20* pMemory;
    Entry_140867D20* pLast;
};
struct Entries_140867D20
{
    Entry_140867D20* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    void sub_000000014086B2E0(unsigned long long nWanted);   // 0x000000014086B2E0
    Gap_140867D20 sub_000000014086B700(Entry_140867D20* pWhere);   // 0x000000014086B700

    __forceinline Entry_140867D20* Find(unsigned long long nHash) { const Span_140867D20 t = { pData, nSize }; return FindIn(t, nHash); }
    __forceinline void Set(unsigned long long nHash, void* pObject)
    {
        const Span_140867D20 t = { pData, nSize };
        Entry_140867D20* const pEnd = &t.pData[t.nSize];
        Entry_140867D20* const pLower = LowerIn(t, nHash);
        Entry_140867D20* pWhere;
        if (pLower == pEnd)
        {
            if (nSize == nCapacity)
                sub_000000014086B2E0(nCapacity + 1);
            pWhere = &pData[nSize];
            pWhere->nHash = 0;
            pWhere->pObject = nullptr;
            ++nSize;
        }
        else if (pWhere = pLower, nHash < pLower->nHash)
        {
            const long long nOffset = (char*)pLower - (char*)pData;
            const Gap_140867D20 tGap = sub_000000014086B700(pLower);
            Entry_140867D20* const pLive = tGap.pFirst;
            Entry_140867D20* const pMemory = tGap.pMemory;
            if (pLive == pMemory)
            {
                pMemory->nHash = 0;
                pMemory->pObject = nullptr;
            }
            else
            {
                pLive->nHash = 0;
                pLive->pObject = nullptr;
            }
            pWhere = &pData[nOffset >> 4];
        }
        pWhere->nHash = nHash;
        pWhere->pObject = pObject;
    }
};
extern Entries_140867D20 g_0000000141D5F890;   // 0x0000000141D5F890

// 0x0000000140867D20
void* sub_0000000140867D20(const Key_1409EEA70* pDescription)
{
    void* pObject = nullptr;
    const unsigned long long nHash = sub_00000001409EEA70(*(const Key_1409EEA70*)pDescription);
    Entry_140867D20* const pEntry = g_0000000141D5F890.Find(nHash);
    if (pEntry == g_0000000141D5F890.pData + g_0000000141D5F890.nSize)
    {
        if (g_0000000141C1C470->Create(pDescription, &pObject).bFailed)
        {
            sub_0000000140B57020("Render", 4, "<>", 0, "Failed to create vertex buffer format for effect.  The effect may not render correctly.\n\tstride = %u\n\tstepRate = %d\n\tattributeCount = %u", pDescription->nStride, pDescription->nStepRate, pDescription->nAttributes);
            pObject = nullptr;
        }
        g_0000000141D5F890.Set(nHash, pObject);
        return pObject;
    }
    return pEntry->pObject;
}
