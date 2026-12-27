struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Name_14007E2E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x100];                    // 0x18

    Name_14007E2E0(Name_14007E2E0&& tOther);   // 0x000000014007E2E0
    ~Name_14007E2E0()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    Name_14007E2E0& operator=(Name_14007E2E0&& tOther)
    {
        ((String_14007A040*)this)->MoveFrom((String_14007A040&)tOther);
        return *this;
    }
};

struct Path_14047F4B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x400];                    // 0x18

    Path_14047F4B0(Path_14047F4B0&& tOther);   // 0x000000014047F4B0
    ~Path_14047F4B0()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    Path_14047F4B0& operator=(Path_14047F4B0&& tOther)
    {
        ((String_14007A040*)this)->MoveFrom((String_14007A040&)tOther);
        return *this;
    }
};

struct Entry_14047E1D0
{
    unsigned long long nId;             // 0x000
    Name_14007E2E0 tName;               // 0x008
    Path_14047F4B0 tPath;               // 0x120
    unsigned long long nTime;          // 0x538

    __forceinline Entry_14047E1D0(Entry_14047E1D0&& tOther)
        : nId(tOther.nId), tName((Name_14007E2E0&&)tOther.tName), tPath((Path_14047F4B0&&)tOther.tPath), nTime(tOther.nTime)
    {
    }
    __forceinline Entry_14047E1D0& operator=(Entry_14047E1D0&& tOther)
    {
        nId = tOther.nId;
        tName = (Name_14007E2E0&&)tOther.tName;
        tPath = (Path_14047F4B0&&)tOther.tPath;
        nTime = tOther.nTime;
        return *this;
    }
};

inline int CompareName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    int nRight = (unsigned char)*szRight++;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*szLeft++;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft - nRight;
}

// Newest first, then by name.
inline bool IsBefore(const Entry_14047E1D0& a, const Entry_14047E1D0& b)
{
    if (a.nTime != b.nTime)
        return a.nTime >= b.nTime;
    return CompareName(a.tName.pData, b.tName.pData) < 0;
}

// EASTL's insertion_sort of the entries, newest first and then by name.
// 0x000000014047F050
void sub_000000014047F050(Entry_14047E1D0* pFirst, Entry_14047E1D0* pLast)
{
    for (Entry_14047E1D0* pSorted = pFirst + 1; pSorted != pLast; ++pSorted)
    {
        Entry_14047E1D0* pInsert = pSorted;
        Entry_14047E1D0 tInsert((Entry_14047E1D0&&)*pSorted);
        while (pInsert != pFirst && IsBefore(tInsert, pInsert[-1]))
        {
            *pInsert = (Entry_14047E1D0&&)pInsert[-1];
            --pInsert;
        }
        *pInsert = (Entry_14047E1D0&&)tInsert;
    }
}
