extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_14063F090
{
    char aData[0x120];
};
Record_14063F090* sub_000000014063F090(Record_14063F090* pThis, const Record_14063F090* pOther);   // 0x000000014063F090

// std::optional<Record>.
struct OptionalRecord_14063DC00
{
    union
    {
        char cDummy;
        Record_14063F090 tValue;            // 0x000
    };
    bool bHasValue;                         // 0x120

    OptionalRecord_14063DC00() : cDummy(0), bHasValue(false) {}
    explicit OptionalRecord_14063DC00(int) {}
    OptionalRecord_14063DC00(const OptionalRecord_14063DC00& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            sub_000000014063F090(&tValue, &tOther.tValue);
    }
};

// An entry of the list: its name and the record that goes with it.
struct Entry_14063DC00
{
    const char* pName;                      // 0x000
    unsigned long long nNameLength;         // 0x008
    char pad010[0xF8 - 0x10];
    OptionalRecord_14063DC00 tRecord;       // 0x0F8
    char pad220[8];
};

struct Element_14063F490;
void sub_000000014063F490(Element_14063F490* pFirst, Element_14063F490* pLast);   // 0x000000014063F490

// An array of entries, freed unless the top bit of the capacity says its storage is not its own.
struct Entries_14063DC00
{
    Entry_14063DC00* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Entries_14063DC00() : pEntries(nullptr), nCount(0), nCapacity(0) {}
};
void sub_0000000140B85D70(Entries_14063DC00* pEntries);   // 0x0000000140B85D70

struct Name_14063DC00
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

// string_view::compare as written inline.
inline int Compare_14063DC00(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult)
            return nResult;
    }
    return (int)nA - (int)nB;
}

struct Records_14063DC00
{
    OptionalRecord_14063DC00 sub_000000014063DC00(const Name_14063DC00& tName);
};

// The record listed under a name, if any.
// 0x000000014063DC00
OptionalRecord_14063DC00 Records_14063DC00::sub_000000014063DC00(const Name_14063DC00& tName)
{
    Entries_14063DC00 tEntries;
    sub_0000000140B85D70(&tEntries);
    Entry_14063DC00* pFirst = tEntries.pEntries;
    Entry_14063DC00* pLast = pFirst + tEntries.nCount;
    OptionalRecord_14063DC00 tResult(0);
    for (Entry_14063DC00* p = pFirst; p != pLast; ++p)
    {
        if (!Compare_14063DC00(p->pName, p->nNameLength, tName.pText, tName.nLength))
        {
            tResult.bHasValue = p->tRecord.bHasValue;
            if (tResult.bHasValue)
                sub_000000014063F090(&tResult.tValue, &p->tRecord.tValue);
            goto done;
        }
    }
    tResult.bHasValue = false;
done:
    sub_000000014063F490((Element_14063F490*)pFirst, (Element_14063F490*)pLast);
    if (!(tEntries.nCapacity & 0x8000000000000000ull))
        sub_0000000140B3AC60()->Free(pFirst);
    return tResult;
}
