// 0x00000001406019B0  removes the entry whose key equals pKey (same count, same values) from the owner's list and,
// when one was removed, tells the owner through its virtual at +0x60.

struct KeyStrc
{
    int aValues[2];                         // 0x00
    int nCount;                             // 0x08

    bool operator==(const KeyStrc& tRight) const
    {
        if (nCount != tRight.nCount)
            return false;
        for (long long i = 0; i < nCount; ++i)
        {
            if (aValues[i] != tRight.aValues[i])
                return false;
        }
        return true;
    }
};

struct Element_140602190
{
    KeyStrc tKey;                           // 0x00
    char tName[0x28];                       // 0x10  (inline-buffer string)
    long long n38;                          // 0x38
};

struct Array_140602190
{
    Element_140602190* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Element_140602190* sub_0000000140602190(Element_140602190* pWhere);   // 0x0000000140602190

    __forceinline Element_140602190* begin() { return pData; }
    __forceinline Element_140602190* end() { return pData + nCount; }
    __forceinline Element_140602190* FindKey(const KeyStrc& tKey)
    {
        Element_140602190* p = begin();
        Element_140602190* pEnd = end();
        for (; p != pEnd; ++p)
            if (p->tKey == tKey)
                break;
        return p;
    }
    __forceinline void Erase(Element_140602190* p) { sub_0000000140602190(p); }
};

class Owner_1406019B0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void OnEntriesChanged();        // +0x60

    char pad08[0x88 - 0x08];
    Array_140602190 tEntries;               // 0x88

    void sub_00000001406019B0(const KeyStrc* pKey);
};

// 0x00000001406019B0
void Owner_1406019B0::sub_00000001406019B0(const KeyStrc* pKey)
{
    Element_140602190* pEntry = tEntries.FindKey(*pKey);
    if (pEntry != tEntries.end())
    {
        tEntries.Erase(pEntry);
        OnEntriesChanged();
    }
}

