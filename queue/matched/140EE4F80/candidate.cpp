extern "C" int memcmp(const void*, const void*, unsigned long long);

// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
struct Text_140774F60
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline unsigned int Length() const { return pShared ? pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (pShared)
        {
            x = pShared->aText;
            if (pShared->nLength < 0)
                x = *(const char* const*)x;
        }
        return x;
    }
    __forceinline bool Empty2() const
    {
        const char* p = Data();
        return !p || !*p;
    }
    __forceinline bool Empty() const
    {
        const char* p = Data();
        int n = 0;
        if (p && *p)
            n = 1;
        return n == 0;
    }
};
// Characters that need not end in a zero.
struct TextView_140774F60
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline bool Empty() const { return nLength == 0; }
};

// Tells whether a text holds the characters of a view. A missing text equals an empty view.
// 0x0000000140774F60
static __declspec(noinline) bool sub_0000000140774F60(const Text_140774F60& tText, const TextView_140774F60& tView)
{
    if (tView.Empty() || tText.Empty())
        return tText.Empty2() == tView.Empty();
    return tText.Length() == tView.nLength && memcmp(tText.Data(), tView.pText, tView.nLength) == 0;
}


extern int g_0000000141C48F60;   // 0x0000000141C48F60

template<typename T>
struct List_140EE4F80
{
    T* p;                                   // 0x00
    unsigned int n;                         // 0x08

    __forceinline T Last() const { return p[n - 1]; }
};
struct Item_140EE4F80
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void Drop();                    // 0x50
};
struct Target_140EE4F80;
void sub_0000000140EE2300(Item_140EE4F80* pItem, Target_140EE4F80* pTarget);   // 0x0000000140EE2300

struct Group_140EE4F80
{
    unsigned char pad00[0x50];
    Text_140774F60 tName;                   // 0x50
    unsigned char pad58[0x70 - 0x58];
    List_140EE4F80<Item_140EE4F80*> tItems; // 0x70
};
__forceinline const char* Data_140EE4F80(const Shared_00000001405A5060* p)
{
    const char* x;
    if (p)
    {
        x = p->aText;
        if (p->nLength < 0)
            x = *(const char* const*)x;
    }
    else
        x = nullptr;
    return x;
}
__forceinline unsigned int Length_140EE4F80(const Shared_00000001405A5060* p)
{
    return p ? p->nLength & 0x3FFFFFFF : 0;
}
// The characters of a text and their number.
struct View_140EE4F80 : TextView_140774F60
{
    __forceinline View_140EE4F80(const Text_140774F60& t)
    {
        pText = Data_140EE4F80(t.pShared);
        nLength = Length_140EE4F80(t.pShared);
    }
};
struct Owner_140EE4F80
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual void Update();                  // 0x70

    unsigned char pad08[0x100 - 8];
    List_140EE4F80<Group_140EE4F80*> tNew;  // 0x100
    List_140EE4F80<Group_140EE4F80*> tOld;  // 0x110

    __forceinline unsigned int Find(const TextView_140774F60& tName, const Group_140EE4F80*& pFound) const
    {
        const unsigned int n = tNew.n;
        for (unsigned int i = 0; i < n; i = i + 1)
        {
            const Group_140EE4F80* pGroup = tNew.p[i];
            if (pGroup && sub_0000000140774F60(pGroup->tName, tName))
            {
                pFound = pGroup;
                return i;
            }
        }
        return g_0000000141C48F60;
    }

    void sub_0000000140EE4F80();
};

// Hands what the old groups hold to the new groups of the same name.
// 0x0000000140EE4F80
void Owner_140EE4F80::sub_0000000140EE4F80()
{
    for (unsigned int i = 0; i < tOld.n; ++i)
    {
        Group_140EE4F80* pOld = tOld.p[i];
        if (!pOld || pOld->tItems.n == 0)
            continue;
        const Group_140EE4F80* pNew;
        const unsigned int nNew = Find(View_140EE4F80(pOld->tName), pNew);
        if (nNew == (unsigned int)g_0000000141C48F60)
            continue;
        do
        {
            Item_140EE4F80* pItem = pOld->tItems.Last();
            pItem->Drop();
            for (Item_140EE4F80** p = pNew->tItems.p, ** pEnd = p + pNew->tItems.n; p != pEnd; ++p)
                sub_0000000140EE2300(pItem, (Target_140EE4F80*)*p);
        } while (pOld->tItems.n != 0);
    }
    Update();
}
