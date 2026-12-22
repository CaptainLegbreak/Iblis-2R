// takes over another array's elements: its memory when it owns it, otherwise the elements one by one
struct IMemory_14057EA60;
struct MemoryTable_14057EA60
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14057EA60* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct IMemory_14057EA60
{
    MemoryTable_14057EA60* pTable;
};
IMemory_14057EA60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_14057EA60;
struct Handle_14057EA60
{
    Object_14057EA60* pObject;              // 0x00

    __forceinline Handle_14057EA60(Handle_14057EA60&& t) : pObject(t.pObject) { t.pObject = nullptr; }
};
inline void* operator new(unsigned long long, void* p) { return p; }

struct Array_14057EA60
{
    Handle_14057EA60* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14057EA60* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14057EA60*, unsigned long long, unsigned long long) = pMemory->pTable->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity || !bBorrowed)
        {
            pData = static_cast<Handle_14057EA60*>(Allocate(nWanted * sizeof(Handle_14057EA60), 16));
            nCapacity = nWanted;
            bBorrowed = 0;
        }
    }
    void sub_000000014057EA60(Array_14057EA60& tOther);   // 0x000000014057EA60
};

// 0x000000014057EA60
void Array_14057EA60::sub_000000014057EA60(Array_14057EA60& tOther)
{
    if (!tOther.bBorrowed)
    {
        bBorrowed = 0;
        pData = tOther.pData;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nCapacity = 0;
        tOther.pData = nullptr;
        tOther.nSize = 0;
    }
    else
    {
        nSize = 0;
        Handle_14057EA60* p = tOther.pData;
        Handle_14057EA60* const pEnd = p + tOther.nSize;
        const unsigned long long nCount = pEnd - p;
        Reserve(nCount);
        Handle_14057EA60* pTo = pData;
        for (; p != pEnd; ++p, ++pTo)
        {
            Object_14057EA60* pNone = nullptr;
            Object_14057EA60* const pOld = p->pObject;
            p->pObject = pNone;
            pTo->pObject = pOld;
        }
        nSize = nCount;
    }
}
