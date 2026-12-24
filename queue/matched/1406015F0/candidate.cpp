struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// A key: up to a few ints and their count, then a text value.
struct Entry_1406015F0
{
    int aPath[2];                           // 0x00
    int nCount;                             // 0x08
    char aPad0C[0x10 - 0x0C];
    char tValue[0x30];                      // 0x10 (a string)
};

struct Item_140602280
{
    int aPath[2];                           // 0x00
    int nCount;                             // 0x08
    char aPad0C[0x10 - 0x0C];
    const char* pText;                      // 0x10
    unsigned long long nLength;             // 0x18
};

inline bool SamePath_1406015F0(const Entry_1406015F0* pEntry, const Item_140602280* pUpdate)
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

struct Vector_140602280
{
    void PushBack(const Item_140602280& tValue);   // 0x0000000140602280
    Entry_1406015F0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08

    Entry_1406015F0* begin() { return pData; }
    Entry_1406015F0* end() { return pData + nCount; }
    Entry_1406015F0* Find(const Item_140602280* pUpdate)
    {
        Entry_1406015F0* pEntry = begin();
        Entry_1406015F0* pEnd = end();
        for (; pEntry != pEnd; ++pEntry)
        {
            if (SamePath_1406015F0(pEntry, pUpdate))
                break;
        }
        return pEntry;
    }
};

struct Owner_1406015F0;
void sub_0000000140602820(Entry_1406015F0* pBegin, Entry_1406015F0* pEnd, long long nCount, Owner_1406015F0* pOwner);   // 0x0000000140602820

struct Owner_1406015F0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Changed();                 // slot 12
    char aPad08[0x88 - 0x08];
    Vector_140602280 tEntries;         // 0x88

    void sub_00000001406015F0(const Item_140602280* pUpdate);
};

// Sets the text of the entry whose path matches the update, adding the entry when there is none, then reports the change.
// 0x00000001406015F0
void Owner_1406015F0::sub_00000001406015F0(const Item_140602280* pUpdate)
{
    if (pUpdate->nCount <= 0)
        return;
    Vector_140602280* pEntriesLocal = &tEntries;
    Vector_140602280*& pEntries = pEntriesLocal;
    Entry_1406015F0* pEntry = pEntries->Find(pUpdate);
    if (pEntry != pEntries->end())
    {
        ((String_1400357E0*)(pEntry->tValue))->assign(pUpdate->pText, pUpdate->nLength);
    }
    else
    {
        pEntries->PushBack(*(const Item_140602280*)pUpdate);
        Entry_1406015F0* pBeginLocal = pEntries->pData;
    Entry_1406015F0*& pBegin = pBeginLocal;
        long long nBytes = (long long)(pEntries->nCount << 6);
        sub_0000000140602820(pBegin, (Entry_1406015F0*)((char*)pBegin + nBytes), nBytes >> 6, this);
    }
    Changed();
}
