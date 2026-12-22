void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// A string with 0x100 bytes in place.
struct String_1404CA600
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x100];                // 0x18

    String_1404CA600& operator=(const String_1404CA600& tOther)
    {
        if (this != &tOther)
            sub_0000000140069E00(this, tOther.pData, tOther.nSize);
        return *this;
    }
};

struct Entry_1404CA600
{
    unsigned long long nId;             // 0x000
    String_1404CA600 tName;             // 0x008
    String_1404CA600 tPath;             // 0x120
    char pad238[0x538 - 0x238];
    unsigned long long nValue;          // 0x538

    Entry_1404CA600& operator=(const Entry_1404CA600& tOther)
    {
        nId = tOther.nId;
        tName = tOther.tName;
        tPath = tOther.tPath;
        nValue = tOther.nValue;
        return *this;
    }
};

Entry_1404CA600* sub_00000001404CA600(const Entry_1404CA600* pFirst, const Entry_1404CA600* pLast, Entry_1404CA600* pDest);   // 0x00000001404CA600

inline int Compare_1404CB010(const char* a, const char* b)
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
inline bool Before_1404CB010(const Entry_1404CA600& a, const Entry_1404CA600& b)
{
    if (a.nValue != b.nValue)
        return a.nValue > b.nValue;
    return Compare_1404CB010(a.tName.pData, b.tName.pData) < 0;
}

// std::merge of two sorted runs of entries into already constructed storage.
// 0x00000001404CB010
Entry_1404CA600* sub_00000001404CB010(Entry_1404CA600* pFirst1, Entry_1404CA600* pLast1, Entry_1404CA600* pFirst2, Entry_1404CA600* pLast2, Entry_1404CA600* pDest)
{
    if (pFirst1 != pLast1 && pFirst2 != pLast2)
    {
        for (;;)
        {
            if (Before_1404CB010(*pFirst2, *pFirst1))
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
    pDest = sub_00000001404CA600(pFirst1, pLast1, pDest);
    return sub_00000001404CA600(pFirst2, pLast2, pDest);
}
