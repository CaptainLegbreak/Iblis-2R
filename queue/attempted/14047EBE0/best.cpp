void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

// A string with 0x100 bytes in place.
struct String_14047E1D0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x100];                // 0x18

    String_14047E1D0& operator=(const String_14047E1D0& tOther)
    {
        if (this != &tOther)
            sub_00000001400648B0(this, tOther.pData, tOther.nSize);
        return *this;
    }
};

struct Entry_14047E1D0
{
    unsigned long long nId;             // 0x000
    String_14047E1D0 tName;             // 0x008
    String_14047E1D0 tPath;             // 0x120
    char pad238[0x538 - 0x238];
    unsigned long long nValue;          // 0x538

    Entry_14047E1D0& operator=(const Entry_14047E1D0& tOther)
    {
        nId = tOther.nId;
        tName = tOther.tName;
        tPath = tOther.tPath;
        nValue = tOther.nValue;
        return *this;
    }
};

Entry_14047E1D0* sub_000000014047E1D0(const Entry_14047E1D0* pFirst, const Entry_14047E1D0* pLast, Entry_14047E1D0* pDest);   // 0x000000014047E1D0

inline int Compare_14047EBE0(const char* a, const char* b)
{
    int ca = (unsigned char)*a++;
    int cb = (unsigned char)*b++;
    while (ca && ca == cb)
    {
        ca = (unsigned char)*a++;
        cb = (unsigned char)*b++;
    }
    return ca - cb;
}

// Higher values first; equal values by name.
inline bool Before_14047EBE0(const Entry_14047E1D0& a, const Entry_14047E1D0& b)
{
    if (a.nValue != b.nValue)
        return a.nValue > b.nValue;
    return Compare_14047EBE0(a.tName.pData, b.tName.pData) < 0;
}

// std::merge of two sorted runs of entries into already constructed storage.
// 0x000000014047EBE0
Entry_14047E1D0* sub_000000014047EBE0(Entry_14047E1D0* pFirst1, Entry_14047E1D0* pLast1, Entry_14047E1D0* pFirst2, Entry_14047E1D0* pLast2, Entry_14047E1D0* pDest)
{
    if (pFirst1 != pLast1 && pFirst2 != pLast2)
    {
        for (;;)
        {
            if (Before_14047EBE0(*pFirst2, *pFirst1))
            {
                *pDest = *pFirst2;
                ++pDest;
                ++pFirst2;
                if (pFirst2 == pLast2)
                    break;
            }
            else
            {
                *pDest = *pFirst1;
                ++pDest;
                ++pFirst1;
                if (pFirst1 == pLast1)
                    break;
            }
        }
    }
    pDest = sub_000000014047E1D0(pFirst1, pLast1, pDest);
    return sub_000000014047E1D0(pFirst2, pLast2, pDest);
}
