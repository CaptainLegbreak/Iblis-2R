#include <new>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_14020B870
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Table_14020B870;
Entry_14020B870* sub_000000014020B870(Table_14020B870* table, int key);   // 0x000000014020B870
Entry_14020B870* sub_000000014020B8F0(Table_14020B870* array, int key);   // 0x000000014020B8F0

struct Array_1401A97E0;
void sub_00000001401A97E0(Array_1401A97E0* pThis, Array_1401A97E0* pOther);   // 0x00000001401A97E0

// Values by key, sorted.
struct Values
{
    Entry_14020B870* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Values() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~Values() { Release(); }
    void Release()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
    Entry_14020B870* begin() { return pData; }
    Entry_14020B870* end() { return pData + nSize; }
    void Assign(const Values& tOther) { sub_00000001401A97E0((Array_1401A97E0*)this, (Array_1401A97E0*)&tOther); }
    void Erase(Entry_14020B870* p)
    {
        Entry_14020B870* pAt = pData + (p - pData);
        Entry_14020B870* pNext = pAt + 1;
        memmove(pAt, pNext, (pData + nSize - pNext) * sizeof(Entry_14020B870));
        --nSize;
    }
};
// None of them.
struct EmptyValues
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    EmptyValues() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~EmptyValues()
    {
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(pData);
    }
};
// The same with room for some of them inside.
struct LocalValues : Values
{
    char aLocal[16 * sizeof(Entry_14020B870)];   // 0x18

    LocalValues() { Init(); }
    LocalValues(const Values& o)
    {
        Init();
        Assign(o);
    }
    LocalValues(const EmptyValues& o)
    {
        Init();
        Assign((const Values&)o);
    }
    LocalValues(const LocalValues& o)
    {
        Init();
        Assign(o);
    }
    __forceinline void Init()
    {
        nSize = 0;
        pData = (Entry_14020B870*)aLocal;
        nCapacity = 16;
        bNotOwned = 1;
    }
    LocalValues& operator=(LocalValues&& o)
    {
        if (this != &o)
        {
            Release();
            Assign(o);
        }
        return *this;
    }
};
struct UnitValues
{
    int nUnitId;                            // 0x00
    LocalValues tValues;                    // 0x08

};
__forceinline UnitValues* MoveRange(UnitValues* pFrom, UnitValues* pEnd, UnitValues* pTo)
{
    for (; pFrom != pEnd; ++pTo, ++pFrom)
        {
        pTo->nUnitId = pFrom->nUnitId;
        pTo->tValues = (LocalValues&&)pFrom->tValues;
    }
    return pTo;
}
struct sub_00000001402106E0_Element;
void sub_00000001402106E0(sub_00000001402106E0_Element*, sub_00000001402106E0_Element*);   // 0x00000001402106E0
struct Vector_140210530
{
    sub_00000001402106E0_Element& EmplaceBack(const sub_00000001402106E0_Element& tValue);   // 0x0000000140210530
};
struct UnitTable
{
    UnitValues* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    UnitValues* begin() { return pData; }
    UnitValues* end() { return pData + nSize; }
    UnitValues* Find(const int& nUnitId)
    {
        UnitValues* p = begin();
        UnitValues* pEnd = end();
        for (; p != pEnd; ++p)
            if (nUnitId == p->nUnitId)
                break;
        return p == pEnd ? nullptr : p;
    }
    __forceinline UnitValues* Append(const UnitValues& t)
    {
        return (UnitValues*)&((Vector_140210530*)this)->EmplaceBack((const sub_00000001402106E0_Element&)(const UnitValues&)UnitValues(t));
    }
    UnitValues* Add(const int& nUnitId)
    {
        if (!Find(nUnitId))
        {
            return Append(UnitValues{ nUnitId, EmptyValues() });
        }
        return nullptr;
    }
    void Erase(UnitValues* p)
    {
        UnitValues* pTo = pData + (p - pData);
        pTo = MoveRange(pTo + 1, end(), pTo);
        sub_00000001402106E0((sub_00000001402106E0_Element*)pTo, (sub_00000001402106E0_Element*)end());
        --nSize;
    }
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
};
struct StatList
{
    char unk0x00[0xD8];
    UnitTable tUnitStats;                   // 0xD8
};

// Adds to a stat that holds against one unit only (or against all, without a unit). A sum of 0 takes the entry out again.
// 0x000000014020BCF0
void sub_000000014020BCF0(StatList* pStatList, int nLayer_StatId, int nValue, void* pUnit)
{
    const int nUnitId = pUnit ? ((D2UnitStrc*)pUnit)->dwUnitId : -1;
    UnitTable& tTable = pStatList->tUnitStats;
    UnitValues* pValues = tTable.Find(nUnitId);
    if (!pValues)
        pValues = tTable.Add(nUnitId);
    Entry_14020B870* pEntry = sub_000000014020B870((Table_14020B870*)&pValues->tValues, nLayer_StatId);
    if (!pEntry)
        pEntry = sub_000000014020B8F0((Table_14020B870*)&pValues->tValues, nLayer_StatId);
    pEntry->nValue += nValue;
    if (pEntry->nValue == 0)
    {
        pValues->tValues.Erase(pEntry);
        if (pValues->tValues.nSize == 0)
            tTable.Erase(pValues);
    }
}
