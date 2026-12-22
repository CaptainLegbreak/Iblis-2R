// 0x0000000140671260  removes the entry whose key equals pKey (same count, same values) from the owner's list and,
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

struct Element_140671A40
{
    KeyStrc tKey;                           // 0x00
    char tName[0x28];                       // 0x10  (inline-buffer string)
    long long n38;                          // 0x38
};

struct Array_140671A40
{
    Element_140671A40* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Element_140671A40* sub_0000000140671A40(Element_140671A40* pWhere);   // 0x0000000140671A40

    __forceinline Element_140671A40* begin() { return pData; }
    __forceinline Element_140671A40* end() { return pData + nCount; }
    __forceinline Element_140671A40* FindKey(const KeyStrc& tKey)
    {
        Element_140671A40* p = begin();
        Element_140671A40* pEnd = end();
        for (; p != pEnd; ++p)
            if (p->tKey == tKey)
                break;
        return p;
    }
    __forceinline void Erase(Element_140671A40* p) { sub_0000000140671A40(p); }
};

class Owner_140671260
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
    Array_140671A40 tEntries;               // 0x88

    void sub_0000000140671260(const KeyStrc* pKey);
};

// 0x0000000140671260
void Owner_140671260::sub_0000000140671260(const KeyStrc* pKey)
{
    Element_140671A40* pEntry = tEntries.FindKey(*pKey);
    if (pEntry != tEntries.end())
    {
        tEntries.Erase(pEntry);
        OnEntriesChanged();
    }
}

