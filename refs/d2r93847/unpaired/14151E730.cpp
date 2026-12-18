// 0x000000014151E730  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter UI). Calls a blz::function (package_cache\blz\3.11.4\include\blz\func_poly.h) on each
// entry of the list at +0x48 (0x58 bytes each, +0x50 count) whose kind (+0x08) is not 3, then destroys the
// function, which was passed by value. The function's word is the callable's address with bit 0 set when it is
// on the heap, else the callable sits in the word itself; 1 is empty.
#include "D2Assert.h"

struct LootFilterDetailsEntry
{
    unsigned char pad0000[0x08];
    unsigned char nKind;                               // +0x08
    unsigned char pad0009[0x58 - 0x09];
};

struct LootFilterDetailsList
{
    unsigned char pad0000[0x48];
    LootFilterDetailsEntry* pEntries;                  // +0x48
    unsigned long long nEntries;                       // +0x50
};

class LootFilterEntryCallable
{
public:
    virtual void Destroy(bool bFree);                  // +0x00
    virtual void Invoke(LootFilterDetailsEntry* pEntry);   // +0x08
};

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

// blz::function (func_poly.h): the tagged word holds the heap object | 1, or the inline object starts here.
struct LootFilterEntryFunction
{
    unsigned long long nTaggedObject;
    unsigned char aInlineData[0x20];

    __forceinline LootFilterEntryCallable* GetObject()
    {
        if (static_cast<unsigned char>(nTaggedObject) & 1)
            return reinterpret_cast<LootFilterEntryCallable*>(nTaggedObject & ~1ull);
        return reinterpret_cast<LootFilterEntryCallable*>(this);
    }

    __forceinline void operator()(LootFilterDetailsEntry* pEntry)
    {
#line 197 "package_cache\\blz\\3.11.4\\include\\blz\\func_poly.h"
        D2_ASSERT(GetObject());
        GetObject()->Invoke(pEntry);
    }

    __forceinline ~LootFilterEntryFunction()
    {
        if (LootFilterEntryCallable* pObject = GetObject())
        {
            pObject->Destroy(false);
            if (static_cast<unsigned char>(nTaggedObject) & 1)
            {
                DamageAllocator* pAllocator = FOG_GetAllocator();
                void (*pfFree)(DamageAllocator*, void*) = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, GetObject());
            }

            nTaggedObject = 1;
        }
    }
};

// 0x000000014151E730
void sub_000000014151E730_ForEachEntry(LootFilterDetailsList* pList, LootFilterEntryFunction tFunction)
{
    LootFilterDetailsEntry* pEnd = pList->pEntries + pList->nEntries;
    for (LootFilterDetailsEntry* pEntry = pList->pEntries; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nKind != 3)
        {
            tFunction(pEntry);
        }
    }
}
