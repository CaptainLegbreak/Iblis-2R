// Adapted from Iblis-Codex INVENTORY_FreeInventory (1.14d) and D2MOO's Inventory.cpp (MIT). D2R keeps the grids in a
// blz::vector and frees through the allocator objects.
#include "D2Assert.h"

typedef unsigned long long Size;

struct D2UnitStrc;

struct D2AllocatorStrc
{
    virtual void Fn00();
    virtual void Fn08();
    virtual void Fn10();
    virtual void Fn18();
    virtual void Free(void* pMemory);
};

void sub_0000000140A20BB0();                    // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();        // 0x0000000140A20C80
struct DamageAllocator : D2AllocatorStrc {};
DamageAllocator* FOG_GetAllocator();            // 0x00000001412063C0
int INVENTORY_RemoveItem(D2UnitStrc* pItem);    // 0x000000014038BA30

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*); // 0x0000000140075BF0

struct D2InventoryGridStrc
{
    char pad0[0x18];
    D2UnitStrc** ppItems;
};

template<class T>
__forceinline void D2_FreeMemory(T* const& pMemory)
{
    sub_0000000140A20BB0();
    T* const p = pMemory;
    if (p)
    {
        sub_0000000140A20C80()->Free(p);
    }
}

struct D2InventoryGridVector
{
    static const long long InlineFlag = (long long)0x8000000000000000ull;

    D2InventoryGridStrc* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2InventoryGridStrc& get(Size n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }

    __forceinline void clear() { nSize = 0; }

    __forceinline ~D2InventoryGridVector()
    {
        if (nCapacity >= 0)
        {
            D2InventoryGridStrc* const p = pData;
            FOG_GetAllocator()->Free(p);
            pData = nullptr;
        }
    }
};

struct D2InventoryNodeStrc
{
    char pad0[0x10];
    D2InventoryNodeStrc* pNext;
};

struct D2InventoryStrc
{
    unsigned int dwSignature;
    unsigned int _unk0x04;
    void* _unk0x08;
    D2UnitStrc* pFirstItem;
    void* _unk0x18;
    D2InventoryGridVector tGrids;
    void* _unk0x38;
    D2UnitStrc* pCursorItem;
    void* _unk0x48;
    D2InventoryNodeStrc* pFirstNode;
};

template<class T>
__forceinline void D2_DeleteObject(T* pObject)
{
    sub_0000000140A20BB0();
    D2AllocatorStrc* pAllocator = sub_0000000140A20C80();
    if (pObject)
    {
        pObject->~T();
        pAllocator->Free(pObject);
    }
}

// 0x0000000140388090
void sub_0000000140388090(D2InventoryStrc* pInventory)
{
    if (!pInventory)
    {
        return;
    }

#line 567 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory->dwSignature == 0x01020304);
    if (pInventory->dwSignature != 0x01020304)
    {
        return;
    }

    if (pInventory->pCursorItem)
    {
        INVENTORY_RemoveItem(pInventory->pCursorItem);
    }

    while (pInventory->pFirstItem)
    {
        INVENTORY_RemoveItem(pInventory->pFirstItem);
    }

    for (Size i = 0; i < pInventory->tGrids.nSize; ++i)
    {
        D2InventoryGridStrc& tGrid = pInventory->tGrids.get(i);
        if (tGrid.ppItems)
        {
            D2_FreeMemory(tGrid.ppItems);
        }
    }
    pInventory->tGrids.clear();

    D2InventoryNodeStrc* pNextNode = nullptr;
    for (D2InventoryNodeStrc* pNode = pInventory->pFirstNode; pNode; pNode = pNextNode)
    {
        pNextNode = pNode->pNext;
        D2_FreeMemory(pNode);
    }

    D2_DeleteObject(pInventory);
}
