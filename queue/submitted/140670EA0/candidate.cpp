void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// A key: up to a few ints and their count, then a text value.
struct Entry_140670EA0
{
    int aPath[2];                           // 0x00
    int nCount;                             // 0x08
    char aPad0C[0x10 - 0x0C];
    char tValue[0x30];                      // 0x10 (a string)
};

struct Update_140670EA0
{
    int aPath[2];                           // 0x00
    int nCount;                             // 0x08
    char aPad0C[0x10 - 0x0C];
    const char* pText;                      // 0x10
    unsigned long long nLength;             // 0x18
};

inline bool SamePath_140670EA0(const Entry_140670EA0* pEntry, const Update_140670EA0* pUpdate)
{
    if (pEntry->nCount != pUpdate->nCount)
        return false;
    for (long long i = 0; i < pEntry->nCount; ++i)
    {
        if (pEntry->aPath[i] != pUpdate->aPath[i])
            return false;
    }
    return true;
}

struct EntryVector_140670EA0
{
    Entry_140670EA0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08

    Entry_140670EA0* begin() { return pData; }
    Entry_140670EA0* end() { return pData + nCount; }
    Entry_140670EA0* Find(const Update_140670EA0* pUpdate)
    {
        Entry_140670EA0* pEntry = begin();
        Entry_140670EA0* pEnd = end();
        for (; pEntry != pEnd; ++pEntry)
        {
            if (SamePath_140670EA0(pEntry, pUpdate))
                break;
        }
        return pEntry;
    }
};

struct Owner_140670EA0;
void sub_0000000140671B30(EntryVector_140670EA0* pVector, const Update_140670EA0* pUpdate);   // 0x0000000140671B30
void sub_00000001406720D0(Entry_140670EA0* pBegin, Entry_140670EA0* pEnd, long long nCount, Owner_140670EA0* pOwner);   // 0x00000001406720D0

struct Owner_140670EA0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Changed();                 // slot 12
    char aPad08[0x88 - 0x08];
    EntryVector_140670EA0 tEntries;         // 0x88

    void sub_0000000140670EA0(const Update_140670EA0* pUpdate);
};

// Sets the text of the entry whose path matches the update, adding the entry when there is none, then reports the change.
// 0x0000000140670EA0
void Owner_140670EA0::sub_0000000140670EA0(const Update_140670EA0* pUpdate)
{
    if (pUpdate->nCount <= 0)
        return;
    EntryVector_140670EA0* pEntriesLocal = &tEntries;
    EntryVector_140670EA0*& pEntries = pEntriesLocal;
    Entry_140670EA0* pEntry = pEntries->Find(pUpdate);
    if (pEntry != pEntries->end())
    {
        sub_0000000140069E00(pEntry->tValue, pUpdate->pText, pUpdate->nLength);
    }
    else
    {
        sub_0000000140671B30(pEntries, pUpdate);
        Entry_140670EA0* pBeginLocal = pEntries->pData;
    Entry_140670EA0*& pBegin = pBeginLocal;
        long long nBytes = (long long)(pEntries->nCount << 6);
        sub_00000001406720D0(pBegin, (Entry_140670EA0*)((char*)pBegin + nBytes), nBytes >> 6, this);
    }
    Changed();
}
