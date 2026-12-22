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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_1410FA190
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_1410FA190;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_1410FA190
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_1410FA190* pOwner;                // 0x08

    BoundArgs_1410FA190(Owner_1410FA190* p) : pOwner(p) {}
};
struct Bound_1410FA190
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_1410FA190 tArgs;              // 0x08

    Bound_1410FA190(void (*pfn)(), Owner_1410FA190* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_1410FA190(Bound_1410FA190&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

extern void* g_00000001417BD8A0[];   // 0x00000001417BD8A0
struct Impl_1410FA190
{
    void** pVtbl;                           // 0x00
    Bound_1410FA190 tBound;                 // 0x08

    Impl_1410FA190(void** p, Bound_1410FA190&& t) : tBound(static_cast<Bound_1410FA190&&>(t)) { pVtbl = p; }
};

// blz::function
struct Function_1410FA190
{
    Slot_1410FA190 tSlot;                   // 0x00

    Function_1410FA190(void** pVtbl, void (*pfnHandler)(), Owner_1410FA190* pOwner)
    {
        void* pWhere = this;
        if (pWhere)                         // placement new tests its pointer here
            ::new (pWhere) Impl_1410FA190(pVtbl, Bound_1410FA190(pfnHandler, pOwner));
    }
    __forceinline Function_1410FA190(Function_1410FA190&& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014008F8C0(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    __forceinline ~Function_1410FA190() { Reset(); }
    FunctionImplBase* Get() { return tSlot.Get(); }
    __forceinline void Reset()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tSlot);
        }
    }
};

// Removes the handler when it goes out of scope.
struct ScopedConnection_1410FA190
{
    Function_1410FA190 tRemove;             // 0x00

    ScopedConnection_1410FA190(Function_1410FA190&& t) : tRemove(static_cast<Function_1410FA190&&>(t)) {}
    __forceinline ~ScopedConnection_1410FA190()
    {
        if (tRemove.Get())
        {
            tRemove.Get()->Invoke();
            tRemove.Reset();
        }
    }
};
struct ConnectionList_1410F4210
{
    void sub_00000001410F4210(ScopedConnection_1410FA190&& tConnection);   // 0x00000001410F4210
};

struct HandlerTables_1410EB6D0
{
    Function_1410FA190 sub_00000001410EB6D0(Function_1410FA190&& tCallback);   // 0x00000001410EB6D0
};
struct HashNode_140C0FD50
{
    HashNode_140C0FD50* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

// The client's services by type key.
struct HashMap_140C0FD50
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140C0FD50** ppBuckets;         // 0x40
};

extern unsigned long long g_000000014199B788;   // 0x000000014199B788

inline unsigned long long HashKey_140C0FD50(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// The lookup's own body: the original keeps r10 across the call, which the compiler only does when it sees the callee.
// 0x0000000140C0FD50
static __declspec(noinline) void* sub_0000000140C0FD50(const HashMap_140C0FD50* pMap)
{
    const unsigned long long nKey = g_000000014199B788;
    HashNode_140C0FD50* pNode = pMap->ppBuckets[HashKey_140C0FD50(nKey) & (pMap->nBuckets - 1)];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}

void sub_00000001410FA460(char* pOwner);   // 0x00000001410FA460
struct Owner_1410FA190
{
    void* pUnknown00;                       // 0x00
    const HashMap_140C0FD50* pClient;       // 0x08
    char aUnknown10[0x28 - 0x10];
    ConnectionList_1410F4210 tConnections;  // 0x28

    void sub_00000001410FA190();
};

// 0x00000001410FA190
void Owner_1410FA190::sub_00000001410FA190()
{
    ConnectionList_1410F4210& tList = tConnections;
    HandlerTables_1410EB6D0* pTables = (HandlerTables_1410EB6D0*)sub_0000000140C0FD50(pClient);
    tList.sub_00000001410F4210(ScopedConnection_1410FA190(pTables->sub_00000001410EB6D0(
        Function_1410FA190(g_00000001417BD8A0, (void (*)())&sub_00000001410FA460, this))));
}
