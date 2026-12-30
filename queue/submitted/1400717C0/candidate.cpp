struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1400717C0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    unsigned char n10;                      // 0x10

    Entry_1400717C0() {}
    Entry_1400717C0(int a, int b, int c, int d, unsigned char e) : n00(a), n04(b), n08(c), n0C(d), n10(e) {}
};
struct List_1400717C0
{
    Entry_1400717C0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // the top bit marks storage that the list does not own

    __forceinline Entry_1400717C0* Grow(unsigned long long nRequired)
    {
        const unsigned long long nHalf = nCapacity / 2;
        unsigned long long nNew = nCapacity + nHalf;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
        const unsigned long long nBytes = nNew * sizeof(Entry_1400717C0);
        for (int i = 0; i < 1; ++i) {}   // non-original: it keeps the size ahead of the allocator's table
        return static_cast<Entry_1400717C0*>(pAllocator->Allocate(nBytes, 16));
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired <= nCapacity)
            return;
        Entry_1400717C0* const pNew = Grow(nRequired);
        Entry_1400717C0* pTo = pNew;
        for (Entry_1400717C0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
        bNotOwned = 0;
        pData = pNew;
    }
    __forceinline void PushBack(const Entry_1400717C0& tValue)
    {
        const unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_1400717C0* const p = pData + nSize;
        if (nIndex < nSize)
            *p = pData[nIndex];
        else
            *p = tValue;
        ++nSize;
    }
};
struct Settings_077F30
{
    char pad00[0x80];
    List_1400717C0 tList;                   // 0x80
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
void sub_00000001400719A0(int n00);   // 0x00000001400719A0

// Puts an entry into the list, after the one that has the same first number has gone from it.
// 0x00000001400717C0
bool sub_00000001400717C0(int n00, int n04, int n08, unsigned char n10, int n0C)
{
    sub_00000001400719A0(n00);
    Entry_1400717C0 tEntry;
    tEntry.n00 = n00;
    tEntry.n04 = n04;
    tEntry.n08 = n08;
    tEntry.n10 = n10;
    tEntry.n0C = n0C;
    g_0000000141D22448->tList.PushBack(tEntry);
    return true;
}
