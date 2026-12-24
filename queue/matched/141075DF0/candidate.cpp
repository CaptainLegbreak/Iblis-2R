// Registers a member function of the owner as a handler in the connection's handler table and keeps the returned
// remover in the owner's list of scoped connections.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct FunctionImplBase
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_141075DF0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_141075DF0;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_141075DF0
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_141075DF0* pOwner;                // 0x08

    BoundArgs_141075DF0(Owner_141075DF0* p) : pOwner(p) {}
};
struct Bound_141075DF0
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_141075DF0 tArgs;              // 0x08

    Bound_141075DF0(void (*pfn)(), Owner_141075DF0* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_141075DF0(Bound_141075DF0&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

extern void* g_00000001416A0E80[];   // 0x00000001416A0E80
struct Impl_141075DF0
{
    void** pVtbl;                           // 0x00
    Bound_141075DF0 tBound;                 // 0x08

    Impl_141075DF0(void** p, Bound_141075DF0&& t) : tBound(static_cast<Bound_141075DF0&&>(t)) { pVtbl = p; }
};

// blz::function
struct Function_141075DF0
{
    Slot_141075DF0 tSlot;                   // 0x00

    Function_141075DF0(void** pVtbl, void (*pfnHandler)(), Owner_141075DF0* pOwner)
    {
        void* pWhere = this;
        if (pWhere)                         // placement new tests its pointer here
            ::new (pWhere) Impl_141075DF0(pVtbl, Bound_141075DF0(pfnHandler, pOwner));
    }
    __forceinline Function_141075DF0(Function_141075DF0&& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014007FF80(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    __forceinline ~Function_141075DF0() { Reset(); }
    FunctionImplBase* Get() { return tSlot.Get(); }
    __forceinline void Reset()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&tSlot);
        }
    }
};

// Removes the handler when it goes out of scope.
struct ScopedConnection_141075DF0
{
    Function_141075DF0 tRemove;             // 0x00

    ScopedConnection_141075DF0(Function_141075DF0&& t) : tRemove(static_cast<Function_141075DF0&&>(t)) {}
    __forceinline ~ScopedConnection_141075DF0()
    {
        if (tRemove.Get())
        {
            tRemove.Get()->Invoke();
            tRemove.Reset();
        }
    }
};
struct ConnectionList_14106FF30
{
    void PushBack(ScopedConnection_141075DF0&& tConnection);   // 0x000000014106FF30
};

struct HandlerTables_141067400
{
    Function_141075DF0 sub_0000000141067400(Function_141075DF0&& tCallback);   // 0x0000000141067400
};
struct HashNode_140B95090
{
    HashNode_140B95090* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

// The client's services by type key.
struct HashMap_140B95090
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140B95090** ppBuckets;         // 0x40
};

extern unsigned long long g_00000001418AC6F8;   // 0x00000001418AC6F8

inline unsigned long long HashKey_140B95090(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// The lookup's own body: the original keeps r10 across the call, which the compiler only does when it sees the callee.
// 0x0000000140B95090
static __declspec(noinline) void* sub_0000000140B95090(const HashMap_140B95090* pMap)
{
    const unsigned long long nKey = g_00000001418AC6F8;
    HashNode_140B95090* pNode = pMap->ppBuckets[HashKey_140B95090(nKey) & (pMap->nBuckets - 1)];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}

void sub_00000001410760C0(char* pOwner);   // 0x00000001410760C0
struct Owner_141075DF0
{
    void* pUnknown00;                       // 0x00
    const HashMap_140B95090* pClient;       // 0x08
    char aUnknown10[0x28 - 0x10];
    ConnectionList_14106FF30 tConnections;  // 0x28

    void sub_0000000141075DF0();
};

// 0x0000000141075DF0
void Owner_141075DF0::sub_0000000141075DF0()
{
    ConnectionList_14106FF30& tList = tConnections;
    HandlerTables_141067400* pTables = (HandlerTables_141067400*)sub_0000000140B95090(pClient);
    tList.PushBack(ScopedConnection_141075DF0(pTables->sub_0000000141067400(
        Function_141075DF0(g_00000001416A0E80, (void (*)())&sub_00000001410760C0, this))));
}
