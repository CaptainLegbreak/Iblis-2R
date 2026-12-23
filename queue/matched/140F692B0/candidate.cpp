extern "C" int memcmp(const void*, const void*, unsigned long long);

// The characters of a shared text, after their count and length.
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
struct Text_1407E6080
{
    Shared_0000000140614050* pShared;       // 0x00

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
struct TextView_1407E6080
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline bool Empty() const { return nLength == 0; }
};

// Tells whether a text holds the characters of a view. A missing text equals an empty view.
// 0x00000001407E6080
static __declspec(noinline) bool sub_00000001407E6080(const Text_1407E6080& tText, const TextView_1407E6080& tView)
{
    if (tView.Empty() || tText.Empty())
        return tText.Empty2() == tView.Empty();
    return tText.Length() == tView.nLength && memcmp(tText.Data(), tView.pText, tView.nLength) == 0;
}


extern int g_0000000141D38140;   // 0x0000000141D38140

template<typename T>
struct List_140F692B0
{
    T* p;                                   // 0x00
    unsigned int n;                         // 0x08

    __forceinline T Last() const { return p[n - 1]; }
};
struct Item_140F692B0
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void Drop();                    // 0x50
};
struct Target_140F692B0;
void sub_0000000140F66630(Item_140F692B0* pItem, Target_140F692B0* pTarget);   // 0x0000000140F66630

struct Group_140F692B0
{
    unsigned char pad00[0x50];
    Text_1407E6080 tName;                   // 0x50
    unsigned char pad58[0x70 - 0x58];
    List_140F692B0<Item_140F692B0*> tItems; // 0x70
};
__forceinline const char* Data_140F692B0(const Shared_0000000140614050* p)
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
__forceinline unsigned int Length_140F692B0(const Shared_0000000140614050* p)
{
    return p ? p->nLength & 0x3FFFFFFF : 0;
}
// The characters of a text and their number.
struct View_140F692B0 : TextView_1407E6080
{
    __forceinline View_140F692B0(const Text_1407E6080& t)
    {
        pText = Data_140F692B0(t.pShared);
        nLength = Length_140F692B0(t.pShared);
    }
};
struct Owner_140F692B0
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual void Update();                  // 0x70

    unsigned char pad08[0x100 - 8];
    List_140F692B0<Group_140F692B0*> tNew;  // 0x100
    List_140F692B0<Group_140F692B0*> tOld;  // 0x110

    __forceinline unsigned int Find(const TextView_1407E6080& tName, const Group_140F692B0*& pFound) const
    {
        const unsigned int n = tNew.n;
        for (unsigned int i = 0; i < n; i = i + 1)
        {
            const Group_140F692B0* pGroup = tNew.p[i];
            if (pGroup && sub_00000001407E6080(pGroup->tName, tName))
            {
                pFound = pGroup;
                return i;
            }
        }
        return g_0000000141D38140;
    }

    void sub_0000000140F692B0();
};

// Hands what the old groups hold to the new groups of the same name.
// 0x0000000140F692B0
void Owner_140F692B0::sub_0000000140F692B0()
{
    for (unsigned int i = 0; i < tOld.n; ++i)
    {
        Group_140F692B0* pOld = tOld.p[i];
        if (!pOld || pOld->tItems.n == 0)
            continue;
        const Group_140F692B0* pNew;
        const unsigned int nNew = Find(View_140F692B0(pOld->tName), pNew);
        if (nNew == (unsigned int)g_0000000141D38140)
            continue;
        do
        {
            Item_140F692B0* pItem = pOld->tItems.Last();
            pItem->Drop();
            for (Item_140F692B0** p = pNew->tItems.p, ** pEnd = p + pNew->tItems.n; p != pEnd; ++p)
                sub_0000000140F66630(pItem, (Target_140F692B0*)*p);
        } while (pOld->tItems.n != 0);
    }
    Update();
}
