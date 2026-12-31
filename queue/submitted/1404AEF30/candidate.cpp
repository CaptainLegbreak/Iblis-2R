extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
struct IMemory_1404AF7A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1404AF7A0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct List_1404AF7A0
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void Assign(List_1404AF7A0* pOther);   // 0x00000001401A97E0
    __forceinline void Take(List_1404AF7A0* pOther)
    {
        if (this != pOther)
        {
            if (!bBorrowed)
            {
                void* const pOld = pItems;
                sub_0000000140B3AC60()->Free(pOld);
                pItems = nullptr;
            }
            Assign(pOther);
        }
    }
};
struct String_14007A040
{
    const char* pText;                      // 0x00
    unsigned long long nSize;             // 0x08
    void* a10[9];                           // 0x10

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Item_1404AF7A0
{
    String_14007A040 tPart;                 // 0x00
    List_1404AF7A0 tList;                   // 0x58

    __forceinline void Take(Item_1404AF7A0* pOther)
    {
        tPart.MoveFrom(pOther->tPart);
        tList.Take(&pOther->tList);
    }
};
void Element_1404B0140(Item_1404AF7A0* pTo, Item_1404AF7A0* pFrom);   // 0x00000001404B03C0
// iblis: differs the same function, seen through the types this unit names
struct Table_1404B0060;
struct Key_1404B0060;
struct Entry_1404B0060;
Entry_1404B0060* sub_00000001404B0060(const Table_1404B0060* pThis, const Key_1404B0060& tKey);   // 0x00000001404B0060

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404AF7A0
{
    Item_1404AF7A0* pFirst;                 // 0x00
    Item_1404AF7A0* pAssign;                // 0x08
    Item_1404AF7A0* pLast;                  // 0x10
};
struct Vector_1404AF7A0
{
    Gap_1404AF7A0 InsertGap(Item_1404AF7A0* pWhere);   // 0x00000001404AF7A0
    // iblis: differs the count, 1 in every call, was made a constant of the callee and is not passed
};
struct Vector_00000001404AF310
{
    void Reserve(unsigned long long nRequired);   // 0x00000001404AF310
};
struct Result_1404AEF30
{
    Item_1404AF7A0* pWhere;                 // 0x00
    bool bInserted;                         // 0x08
};
static __forceinline int CompareText(const String_14007A040& a, const String_14007A040& b)
{
    const unsigned long long nB = b.nSize; const unsigned long long nA = a.nSize; const char* const pB = b.pText; const char* const pA = a.pText;
    const unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        const int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}
// An array sorted by name, used as a map.
struct Table_1404AEF30
{
    Item_1404AF7A0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1404AF7A0* begin() { return pData; }
    __forceinline Item_1404AF7A0* end() { return pData + nSize; }
    __forceinline void PushBack(Item_1404AF7A0* pItem)
    {
        if (nSize == nCapacity)
            reinterpret_cast<Vector_00000001404AF310*>(this)->Reserve(nCapacity + 1);
        Element_1404B0140(&pData[nSize], pItem);
        ++nSize;
    }
    __forceinline Item_1404AF7A0* InsertAt(Item_1404AF7A0* pWhere, Item_1404AF7A0* pItem)
    {
        const long long nIndex = pWhere - pData;
        const Gap_1404AF7A0 tGap = reinterpret_cast<Vector_1404AF7A0*>(this)->InsertGap(pWhere);
        if (tGap.pFirst == tGap.pAssign)
            Element_1404B0140(tGap.pAssign, pItem);
        else
            tGap.pFirst->Take(pItem);
        return pData + nIndex;
    }
    Result_1404AEF30 sub_00000001404AEF30(Item_1404AF7A0* pItem);
};

// Adds an entry unless its name is there already.
// Debug twin: 0x000000014103ACF0
// 0x00000001404AEF30
Result_1404AEF30 Table_1404AEF30::sub_00000001404AEF30(Item_1404AF7A0* pItem)
{
    Result_1404AEF30 tResult;
    Item_1404AF7A0* pWhere = (Item_1404AF7A0*)sub_00000001404B0060((const Table_1404B0060*)this, (const Key_1404B0060&)*pItem);
    const long long nIndex = pWhere - begin();
    if (pWhere == end())
    {
        PushBack(pItem);
        tResult.pWhere = begin() + nIndex;
        tResult.bInserted = true;
        return tResult;
    }
    if (!(CompareText(pItem->tPart, pWhere->tPart) < 0))
    {
        tResult.pWhere = pWhere;
        tResult.bInserted = false;
        return tResult;
    }
    tResult.pWhere = InsertAt(pWhere, pItem);
    tResult.bInserted = true;
    return tResult;
}
