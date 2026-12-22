// iblis: std:c++17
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
struct Slot_1411204D0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_1411204D0;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_1411204D0
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_1411204D0* pOwner;                // 0x08

    BoundArgs_1411204D0(Owner_1411204D0* p) : pOwner(p) {}
};
struct Bound_1411204D0
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_1411204D0 tArgs;              // 0x08

    Bound_1411204D0(void (*pfn)(), Owner_1411204D0* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_1411204D0(Bound_1411204D0&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

extern void* g_00000001417363A0[];   // 0x00000001417363A0
extern void* g_00000001417BDD08[];   // 0x00000001417BDD08
struct Impl_1411204D0
{
    void** pVtbl;                           // 0x00
    Bound_1411204D0 tBound;                 // 0x08

    Impl_1411204D0(void** p, Bound_1411204D0&& t) : tBound(static_cast<Bound_1411204D0&&>(t)) { pVtbl = p; }
};

// blz::function
struct Function_1411204D0
{
    Slot_1411204D0 tSlot;                   // 0x00

    Function_1411204D0(void** pVtbl, void (*pfnHandler)(), Owner_1411204D0* pOwner)
    {
        ::new (this) Impl_1411204D0(pVtbl, Bound_1411204D0(pfnHandler, pOwner));
    }
    __forceinline Function_1411204D0(Function_1411204D0&& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014008F8C0(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    __forceinline ~Function_1411204D0() { Reset(); }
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
struct ScopedConnection_1411204D0
{
    Function_1411204D0 tRemove;             // 0x00

    ScopedConnection_1411204D0(Function_1411204D0&& t) : tRemove(static_cast<Function_1411204D0&&>(t)) {}
    __forceinline ~ScopedConnection_1411204D0()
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
    void sub_00000001410F4210(ScopedConnection_1411204D0&& tConnection);   // 0x00000001410F4210
};

struct HandlerTables_1410EB6D0
{
    Function_1411204D0 sub_00000001410EB6D0(Function_1411204D0&& tCallback);   // 0x00000001410EB6D0
    Function_1411204D0 sub_00000001410EB7E0(Function_1411204D0&& tCallback);   // 0x00000001410EB7E0
};
struct Client_140C0FD50
{
    HandlerTables_1410EB6D0* sub_0000000140C0FD50();   // 0x0000000140C0FD50
};

void sub_0000000141121C20();   // 0x0000000141121C20
void sub_0000000141121CE0();   // 0x0000000141121CE0
struct Owner_1411204D0
{
    void* pUnknown00;                       // 0x00
    Client_140C0FD50* pClient;              // 0x08
    char aUnknown10[0x238 - 0x10];
    ConnectionList_1410F4210 tConnections;  // 0x238

    void sub_00000001411204D0();
};

// 0x00000001411204D0
void Owner_1411204D0::sub_00000001411204D0()
{
    HandlerTables_1410EB6D0* pTables = pClient->sub_0000000140C0FD50();
    tConnections.sub_00000001410F4210(ScopedConnection_1411204D0(pTables->sub_00000001410EB6D0(
        Function_1411204D0(g_00000001417BDD08, &sub_0000000141121C20, this))));
    tConnections.sub_00000001410F4210(ScopedConnection_1411204D0(pTables->sub_00000001410EB7E0(
        Function_1411204D0(g_00000001417363A0, &sub_0000000141121CE0, this))));
}
