struct String_1404CA600
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x100];                // 0x18
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same object under the type this unit uses

inline String_1404CA600& Assign(String_1404CA600& tTo, const String_1404CA600& tFrom)
{
    if (&tTo != &tFrom)
        sub_0000000140069E00(&tTo, tFrom.pData, tFrom.nSize);
    return tTo;
}

struct Entry_1404CA600
{
    unsigned long long nId;             // 0x000
    String_1404CA600 tName;             // 0x008
    String_1404CA600 tPath;             // 0x120
    char pad238[0x538 - 0x238];
    unsigned long long nValue;          // 0x538

    __forceinline Entry_1404CA600& operator=(const Entry_1404CA600& tOther)
    {
        nId = tOther.nId;
        Assign(tName, tOther.tName);
        Assign(tPath, tOther.tPath);
        nValue = tOther.nValue;
        return *this;
    }
};
struct Less_1404CA600
{
    bool operator()(const Entry_1404CA600& a, const Entry_1404CA600& b) const { return a.nId < b.nId; }
};
// The comparator of both is an empty object, which the link dropped.
void sub_00000001404CB480(Entry_1404CA600* pFirst, Entry_1404CA600* pLast);   // 0x00000001404CB480
Entry_1404CA600* sub_00000001404CB010(Entry_1404CA600* pFirst1, Entry_1404CA600* pLast1, Entry_1404CA600* pFirst2, Entry_1404CA600* pLast2, Entry_1404CA600* pResult);   // 0x00000001404CB010

// EASTL's merge_sort_buffer: sorts the entries through a buffer of the same length, short ranges by insertion.
// 0x00000001404CABB0
void sub_00000001404CABB0(Entry_1404CA600* first, Entry_1404CA600* last, Entry_1404CA600* pBuffer, Less_1404CA600 compare)
{
    const long long nCount = last - first;
    if (nCount <= 32)
    {
        if (nCount > 1)
            sub_00000001404CB480(first, last);
        return;
    }
    const long long nMid = nCount / 2;
    Entry_1404CA600* half = first + nMid;
    if ((half - first) > 1)
    {
        const long long nQ1 = (half - first) / 2;
        Entry_1404CA600* part = first + nQ1;
        sub_00000001404CABB0(first, part, pBuffer, compare);
        sub_00000001404CABB0(part, half, pBuffer + nQ1, compare);
        sub_00000001404CB010(first, part, part, half, pBuffer);
    }
    else
        *pBuffer = *first;
    if ((last - half) > 1)
    {
        const long long nQ2 = ((last - half) + nCount) / 2;
        Entry_1404CA600* part = first + nQ2;
        sub_00000001404CABB0(half, part, pBuffer + nMid, compare);
        sub_00000001404CABB0(part, last, pBuffer + nQ2, compare);
        sub_00000001404CB010(half, part, part, last, pBuffer + nMid);
    }
    else
        *(pBuffer + nMid) = *half;
    sub_00000001404CB010(pBuffer, pBuffer + nMid, pBuffer + nMid, pBuffer + nCount, first);
}
