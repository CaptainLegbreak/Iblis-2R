// iblis: std:c++17
#include <atomic>
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                     // 0x08
    std::atomic<int> nWeaks;                    // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool Lock()
    {
        int n = nUses.load();
        while (n != 0)
            if (nUses.compare_exchange_weak(n, n + 1))
                return true;
        return false;
    }
};
struct Sampler;
struct SamplerPtr
{
    Sampler* pObject;                           // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline SamplerPtr() : pObject(nullptr), pRep(nullptr) {}
    __forceinline SamplerPtr(const SamplerPtr& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->Lock())
            pObject = nullptr;
    }
};
struct Allocator_141472600
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
__forceinline Allocator_141472600* GetAllocator() { return reinterpret_cast<Allocator_141472600*>(FOG_GetAllocator()); }
// Whose messages: the service and the name.
struct Key
{
    String_1400357E0 tService;                  // 0x00
    String_1400357E0 tName;                     // 0x28

    __forceinline Key(const Key& t) : tService(t.tService), tName(t.tName) {}
};
struct Node_00000001414724A0
{
    Node_00000001414724A0* pParent;             // 0x00
    Node_00000001414724A0* pRight;              // 0x08
    Node_00000001414724A0* pLeft;               // 0x10
    bool bBlack;                                // 0x18
    Key tKey;                                   // 0x20
    SamplerPtr t;                               // 0x70
};
struct Value
{
    Key tKey;
    SamplerPtr t;

    __forceinline Value(const Value& a) : tKey(a.tKey), t(a.t) {}
};
// Copies a part of the tree of samplers.
// 0x0000000141472600
Node_00000001414724A0* sub_0000000141472600(void* pTree, Node_00000001414724A0* pSource, Node_00000001414724A0* pParent)
{
    if (!pSource)
        return nullptr;
    Node_00000001414724A0* const p = static_cast<Node_00000001414724A0*>(GetAllocator()->Allocate(sizeof(Node_00000001414724A0), 0x10));
    reinterpret_cast<Value*>(&p->tKey)->Value::Value(*reinterpret_cast<const Value*>(&pSource->tKey));
    p->pParent = pParent;
    p->pRight = sub_0000000141472600(pTree, pSource->pRight, p);
    p->pLeft = sub_0000000141472600(pTree, pSource->pLeft, p);
    p->bBlack = pSource->bBlack;
    return p;
}
