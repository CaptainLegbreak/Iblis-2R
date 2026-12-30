// iblis: eh:sc
// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

template <int nInline>
struct Text
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
    char aInline[nInline];                  // 0x18
};
template <class T>
struct Vector
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
};
template <class T>
inline void FreeStorage(T& tHolder)
{
    if (tHolder.nCapacity >= 0)
    {
        void* pMemory = tHolder.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
template <class T>
inline void ReleaseStorage(T& tHolder)
{
    if (tHolder.nCapacity >= 0)
    {
        void* pMemory = tHolder.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        tHolder.pData = nullptr;
    }
}

struct Element_14047E150;
void sub_000000014047E150(Element_14047E150* pFirst, Element_14047E150* pLast);   // 0x000000014047E150
struct Element_14047E150 { char a[0x540]; };
struct sub_0000000140BB3000_Entry;
void sub_0000000140B903A0(sub_0000000140BB3000_Entry* pFirst, sub_0000000140BB3000_Entry* pLast);   // 0x0000000140B903A0
struct sub_0000000140BB3000_Entry { char a[0x128]; };
struct Optional_140B8F690 { char a[0x158]; };
void sub_0000000140B8F690(Optional_140B8F690* pOptional);   // 0x0000000140B8F690
struct D2Object1404817F0Strc { char a[0x4F8]; };
void sub_00000001404817F0(D2Object1404817F0Strc* pObject);   // 0x00000001404817F0
struct Array_140B8F730 { char a[0xB08]; };
void sub_0000000140B8F730(Array_140B8F730* pArray);   // 0x0000000140B8F730
struct Map_140B8F7D0 { char a[0x20]; };
void sub_0000000140B8F7D0(Map_140B8F7D0* pMap);   // 0x0000000140B8F7D0
struct Table_140AA0CC0 { char a[0x20]; };
void sub_0000000140AA0CC0(Table_140AA0CC0* pTable);   // 0x0000000140AA0CC0

struct sub_0000000140BB6D30_State
{
    Text<0x100> tText;                      // 0x0000
    Text<0x20> tText118;                    // 0x0118
    Vector<Element_14047E150> tElements;    // 0x0150
    char pad0168[0xA978 - 0x168];
    Text<0x118> tTextA978;                  // 0xA978
    Table_140AA0CC0 tTable;                 // 0xAAA8
    Map_140B8F7D0 tMap;                     // 0xAAC8
    Array_140B8F730 tArray;                 // 0xAAE8
    Vector<sub_0000000140BB3000_Entry> tEntries;    // 0xB5F0
    char padB608[0xE448 - 0xB608];
    D2Object1404817F0Strc tE448;            // 0xE448
    Optional_140B8F690 tOptional;           // 0xE940
    Text<0x40> tTextEA98;                   // 0xEA98
    Text<0x40> tTextEAF0;                   // 0xEAF0
    Text<0x18> tTextEB48;                   // 0xEB48
    Text<0x20> tTextEB78;                   // 0xEB78
};

struct TableMember
{
    Table_140AA0CC0 tTable;

    ~TableMember() { sub_0000000140AA0CC0(&tTable); }
};
inline void ClearTable(Table_140AA0CC0* pTable) noexcept
{
    sub_0000000140AA0CC0(pTable);
} 

// Destroys the members of a large object, the last one first: seven texts, two vectors, three tables and an optional.
// 0x0000000140B8BF70
void sub_0000000140B8BF70(sub_0000000140BB6D30_State* pState)
{
    FreeStorage(pState->tTextEB78);
    FreeStorage(pState->tTextEB48);
    FreeStorage(pState->tTextEAF0);
    FreeStorage(pState->tTextEA98);
    sub_0000000140B8F690(&pState->tOptional);
    sub_00000001404817F0(&pState->tE448);
    sub_0000000140B903A0(pState->tEntries.pData, pState->tEntries.pData + pState->tEntries.nSize);
    ReleaseStorage(pState->tEntries);
    sub_0000000140B8F730(&pState->tArray);
    sub_0000000140B8F7D0(&pState->tMap);
    ClearTable(&pState->tTable);
    FreeStorage(pState->tTextA978);
    sub_000000014047E150(pState->tElements.pData, pState->tElements.pData + pState->tElements.nSize);
    ReleaseStorage(pState->tElements);
    FreeStorage(pState->tText118);
    FreeStorage(pState->tText);
}
