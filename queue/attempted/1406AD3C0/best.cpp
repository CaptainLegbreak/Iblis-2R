extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_1406AE850
{
    char aData[0x120];
};
Record_1406AE850* sub_00000001406AE850(Record_1406AE850* pThis, const Record_1406AE850* pOther);   // 0x00000001406AE850

// std::optional<Record>.
struct OptionalRecord_1406AD3C0
{
    union
    {
        char cDummy;
        Record_1406AE850 tValue;            // 0x000
    };
    bool bHasValue;                         // 0x120

    OptionalRecord_1406AD3C0() : cDummy(0), bHasValue(false) {}
    explicit OptionalRecord_1406AD3C0(int) {}
    OptionalRecord_1406AD3C0(const OptionalRecord_1406AD3C0& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            sub_00000001406AE850(&tValue, &tOther.tValue);
    }
};

// An entry of the list: its name and the record that goes with it.
struct Entry_1406AD3C0
{
    const char* pName;                      // 0x000
    unsigned long long nNameLength;         // 0x008
    char pad010[0xF8 - 0x10];
    OptionalRecord_1406AD3C0 tRecord;       // 0x0F8
    char pad220[8];
};

struct Element_1406AEC90;
void sub_00000001406AEC90(Element_1406AEC90* pFirst, Element_1406AEC90* pLast);   // 0x00000001406AEC90

// An array of entries, freed unless the top bit of the capacity says its storage is not its own.
struct Entries_1406AD3C0
{
    Entry_1406AD3C0* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Entries_1406AD3C0() : pEntries(nullptr), nCount(0), nCapacity(0) {}
};
void sub_0000000140C00960(Entries_1406AD3C0* pEntries);   // 0x0000000140C00960

struct Name_1406AD3C0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

// string_view::compare as written inline.
inline int Compare_1406AD3C0(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

struct Records_1406AD3C0
{
    OptionalRecord_1406AD3C0 sub_00000001406AD3C0(const Name_1406AD3C0& tName);
};

// The record listed under a name, if any.
// 0x00000001406AD3C0
OptionalRecord_1406AD3C0 Records_1406AD3C0::sub_00000001406AD3C0(const Name_1406AD3C0& tName)
{
    Entries_1406AD3C0 tEntries;
    sub_0000000140C00960(&tEntries);
    Entry_1406AD3C0* pFirst = tEntries.pEntries;
    Entry_1406AD3C0* pLast = pFirst + tEntries.nCount;
    OptionalRecord_1406AD3C0 tResult(0);
    for (Entry_1406AD3C0* p = pFirst; p != pLast; ++p)
    {
        if (!Compare_1406AD3C0(p->pName, p->nNameLength, tName.pText, tName.nLength))
        {
            tResult.bHasValue = p->tRecord.bHasValue;
            if (tResult.bHasValue)
                sub_00000001406AE850(&tResult.tValue, &p->tRecord.tValue);
            goto done;
        }
    }
    tResult.bHasValue = false;
done:
    sub_00000001406AEC90((Element_1406AEC90*)pFirst, (Element_1406AEC90*)pLast);
    if (!(tEntries.nCapacity & 0x8000000000000000ull))
        sub_0000000140BB4BD0()->Free(pFirst);
    return tResult;
}
