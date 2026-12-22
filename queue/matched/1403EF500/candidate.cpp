#include <new>
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The slots of the callable's function table that are used here.
struct FunctionTable_1403EF500
{
    void* (*pfnDestroy)(void* pThis, unsigned int nFlags);
    void* (*pfnInvoke)(void* pThis, const int* pId, const int* pType);
};
extern void* g_00000001417338D8[];   // 0x00000001417338D8

struct Finder_1403EF500
{
    void* pOwner;
};

// A type-erased callable with 0x208 bytes of room for its object: bit 0 of the first word set means it is on the heap.
struct alignas(16) Function_1403EF500
{
    Tagged14005F1C0 tTable;                         // 0x000
    alignas(8) unsigned char aStorage[0x208];       // 0x008

    Function_1403EF500(void* pOwner)
    {
        new (aStorage) Finder_1403EF500{ pOwner };
        tTable.nValue = reinterpret_cast<unsigned long long>(g_00000001417338D8);
    }
    ~Function_1403EF500()
    {
        void* pObject = Get();
        if (pObject)
        {
            (*static_cast<const FunctionTable_1403EF500* const*>(pObject))->pfnDestroy(pObject, 0);
            sub_000000014005F1C0(&tTable);
        }
    }
    void* Get()
    {
        return tTable.bHeap ? reinterpret_cast<void*>(tTable.nValue & ~1ull) : this;
    }
    void* operator()(int nId, int nType)
    {
        void* pObject = Get();
        return (*static_cast<const FunctionTable_1403EF500* const*>(pObject))->pfnInvoke(pObject, &nId, &nType);
    }
};

struct Spec_1403EF500
{
    int nId;                                        // 0x00
    int nType;                                      // 0x04
    unsigned char nFormat;                          // 0x08
};

// Looks up the owner's entry for a specification of format 2, through a callable that wraps the owner.
// 0x00000001403EF500
void* sub_00000001403EF500(void* pOwner, const Spec_1403EF500* pSpec)
{
    Function_1403EF500 fnFind(pOwner);
    void* pResult = nullptr;
    if (pSpec->nFormat == 2)
        pResult = fnFind(pSpec->nId, pSpec->nType);
    return pResult;
}
