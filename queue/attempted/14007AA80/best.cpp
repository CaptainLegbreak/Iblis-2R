// Registers a handler for a message kind, keeping the list sorted by kind; a new one goes ahead of the others of its kind.
struct Entry_14007AA80
{
    unsigned int nKind;                     // 0x00
    void* pHandler;                         // 0x08
};
struct Entry_14007B9F0;
struct Gap_14007B9F0
{
    Entry_14007B9F0* pFirst;                // 0x00
    Entry_14007B9F0* pAssign;               // 0x08
    Entry_14007B9F0* pLast;                 // 0x10
};
struct Vector_14007B9F0
{
    Entry_14007B9F0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Gap_14007B9F0 InsertGap(Entry_14007B9F0* pPosition);   // 0x000000014007B9F0

    Entry_14007AA80* begin() { return reinterpret_cast<Entry_14007AA80*>(pData); }
    Entry_14007AA80* end() { return reinterpret_cast<Entry_14007AA80*>(pData) + nSize; }
    inline void Insert(Entry_14007AA80* pPosition, const Entry_14007AA80& tValue)
    {
        const Gap_14007B9F0 tGap = InsertGap(reinterpret_cast<Entry_14007B9F0*>(pPosition));
        if (tGap.pFirst == tGap.pAssign)
            *reinterpret_cast<Entry_14007AA80*>(tGap.pAssign) = tValue;
        else
            *reinterpret_cast<Entry_14007AA80*>(tGap.pFirst) = tValue;
    }
};
struct Head_14151F380
{
    char pad00[0x28];
    Vector_14007B9F0 tHandlers;             // 0x28
};
Head_14151F380* sub_000000014007A390();   // 0x000000014007A390

template <class T> inline T* Find(T* p, T* pEnd, const T& t)
{
    for (; p != pEnd; ++p)
    {
        if (p->nKind == t.nKind && p->pHandler == t.pHandler)
            break;
    }
    return p;
}
template <class T> inline T* LowerBound(T* pFirst, T* pLast, const T& t)
{
    while (pFirst != pLast)
    {
        T* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKind < t.nKind)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

static __declspec(noinline) void Nothing() {}
inline void Check(bool b) { if (!b) Nothing(); }
inline void Check(bool b, const char* sz) { if (!b) { const char* const* p = &sz; (void)p; } }
inline bool Has(Vector_14007B9F0& t, const Entry_14007AA80& e) { return Find(t.begin(), t.end(), e) != t.end(); }
// 0x000000014007AA80
void sub_000000014007AA80(unsigned int nKind, void* pHandler)
{
    Entry_14007AA80 tEntry = { nKind, pHandler };
    Vector_14007B9F0& t = sub_000000014007A390()->tHandlers;
    if (Find(t.begin(), t.end(), tEntry) != t.end()) Nothing();
    t.Insert(LowerBound(t.begin(), t.end(), tEntry), tEntry);
}
