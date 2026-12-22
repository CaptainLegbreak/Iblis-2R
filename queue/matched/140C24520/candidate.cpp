// Makes the value a node describes when the node is of its type: a new object built from the node, handed to a counted
// pointer; its limit starts at the largest value. Returns whether the type fitted.
#include "D2R/Allocator.h"

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Node_140C24520
{
    void* p00;                              // 0x00
    int nType;                              // 0x08
};

struct Base_1404D2B50
{
    Base_1404D2B50(const Node_140C24520& tNode);   // 0x00000001404D2B50

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    long long nLimit;                       // 0x10
    char unk18[0x40 - 0x18];
};
extern const char g_0000000141718CA8[];   // 0x0000000141718CA8

struct Value_140C24520 : Base_1404D2B50
{
    Value_140C24520(const Node_140C24520& tNode) : Base_1404D2B50(tNode) { pVtbl = g_0000000141718CA8; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

extern const char g_000000014178D6D0[];   // 0x000000014178D6D0

class RefCount_140C24520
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
struct Owner_140C24520
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140C24520* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140C24520(Value_140C24520* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_000000014178D6D0; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140C24520
{
    Value_140C24520* pObject;               // 0x00
    RefCount_140C24520* pRefCount;          // 0x08

    explicit Pointer_140C24520(Value_140C24520* p) : pObject(p), pRefCount((RefCount_140C24520*)new Owner_140C24520(p)) {}
    ~Pointer_140C24520()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140C24520& t)
    {
        Value_140C24520* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140C24520* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140C24520* p) { Pointer_140C24520(p).Swap(*this); }
};

struct Loader_140C24520
{
    void* p00;                              // 0x00
    Pointer_140C24520 tValue;               // 0x08

    bool sub_0000000140C24520(const Node_140C24520& tNode);
};

// 0x0000000140C24520
bool Loader_140C24520::sub_0000000140C24520(const Node_140C24520& tNode)
{
    if (tNode.nType != 0x18)
        return false;
    tValue.Reset(new Value_140C24520(tNode));
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
