// Makes the value a node describes when the node is of its type: a new object built from the node, handed to a counted
// pointer; its limit starts at the largest value. Returns whether the type fitted.
#include "D2R/Allocator.h"

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Node_140BA9970
{
    void* p00;                              // 0x00
    int nType;                              // 0x08
};

struct Base_140486450
{
    Base_140486450(const Node_140BA9970& tNode);   // 0x0000000140486450

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    long long nLimit;                       // 0x10
    char unk18[0x40 - 0x18];
};
extern const char g_000000014162CCD8[];   // 0x000000014162CCD8

struct Value_140BA9970 : Base_140486450
{
    Value_140BA9970(const Node_140BA9970& tNode) : Base_140486450(tNode) { pVtbl = g_000000014162CCD8; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

extern const char g_00000001416A0290[];   // 0x00000001416A0290

class RefCount_140BA9970
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

// The count of an object made by new.
struct Owner_140BA9970
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BA9970* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BA9970(Value_140BA9970* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0290; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BA9970
{
    Value_140BA9970* pObject;               // 0x00
    RefCount_140BA9970* pRefCount;          // 0x08

    explicit Pointer_140BA9970(Value_140BA9970* p) : pObject(p), pRefCount((RefCount_140BA9970*)new Owner_140BA9970(p)) {}
    ~Pointer_140BA9970()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BA9970& t)
    {
        Value_140BA9970* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BA9970* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BA9970* p) { Pointer_140BA9970(p).Swap(*this); }
};

struct Loader_140BA9970
{
    void* p00;                              // 0x00
    Pointer_140BA9970 tValue;               // 0x08

    bool sub_0000000140BA9970(const Node_140BA9970& tNode);
};

// 0x0000000140BA9970
bool Loader_140BA9970::sub_0000000140BA9970(const Node_140BA9970& tNode)
{
    if (tNode.nType != 0x18)
        return false;
    tValue.Reset(new Value_140BA9970(tNode));
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
