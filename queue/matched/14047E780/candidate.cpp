struct String_14047E1D0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x100];                // 0x18
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the same object under the type this unit uses

inline String_14047E1D0& Assign(String_14047E1D0& tTo, const String_14047E1D0& tFrom)
{
    if (&tTo != &tFrom)
        sub_00000001400648B0(&tTo, tFrom.pData, tFrom.nSize);
    return tTo;
}

struct Entry_14047E1D0
{
    unsigned long long nId;             // 0x000
    String_14047E1D0 tName;             // 0x008
    String_14047E1D0 tPath;             // 0x120
    char pad238[0x538 - 0x238];
    unsigned long long nValue;          // 0x538

    __forceinline Entry_14047E1D0& operator=(const Entry_14047E1D0& tOther)
    {
        nId = tOther.nId;
        Assign(tName, tOther.tName);
        Assign(tPath, tOther.tPath);
        nValue = tOther.nValue;
        return *this;
    }
};
struct Less_14047E1D0
{
    bool operator()(const Entry_14047E1D0& a, const Entry_14047E1D0& b) const { return a.nId < b.nId; }
};
// The comparator of both is an empty object, which the link dropped.
void sub_000000014047F050(Entry_14047E1D0* pFirst, Entry_14047E1D0* pLast);   // 0x000000014047F050
Entry_14047E1D0* sub_000000014047EBE0(Entry_14047E1D0* pFirst1, Entry_14047E1D0* pLast1, Entry_14047E1D0* pFirst2, Entry_14047E1D0* pLast2, Entry_14047E1D0* pResult);   // 0x000000014047EBE0

// EASTL's merge_sort_buffer: sorts the entries through a buffer of the same length, short ranges by insertion.
// 0x000000014047E780
void sub_000000014047E780(Entry_14047E1D0* first, Entry_14047E1D0* last, Entry_14047E1D0* pBuffer, Less_14047E1D0 compare)
{
    const long long nCount = last - first;
    if (nCount <= 32)
    {
        if (nCount > 1)
            sub_000000014047F050(first, last);
        return;
    }
    const long long nMid = nCount / 2;
    Entry_14047E1D0* half = first + nMid;
    if ((half - first) > 1)
    {
        const long long nQ1 = (half - first) / 2;
        Entry_14047E1D0* part = first + nQ1;
        sub_000000014047E780(first, part, pBuffer, compare);
        sub_000000014047E780(part, half, pBuffer + nQ1, compare);
        sub_000000014047EBE0(first, part, part, half, pBuffer);
    }
    else
        *pBuffer = *first;
    if ((last - half) > 1)
    {
        const long long nQ2 = ((last - half) + nCount) / 2;
        Entry_14047E1D0* part = first + nQ2;
        sub_000000014047E780(half, part, pBuffer + nMid, compare);
        sub_000000014047E780(part, last, pBuffer + nQ2, compare);
        sub_000000014047EBE0(half, part, part, last, pBuffer + nMid);
    }
    else
        *(pBuffer + nMid) = *half;
    sub_000000014047EBE0(pBuffer, pBuffer + nMid, pBuffer + nMid, pBuffer + nCount, first);
}
