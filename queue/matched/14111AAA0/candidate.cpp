struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Database_14111AAA0;
// What a stored function looks like from outside.
struct ICallable_14111AAA0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Database_14111AAA0* pDatabase);
};
// Bit 0 set: the slot holds a pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Function_14111AAA0
{
    alignas(8) char aStorage[0x28];

    Function_14111AAA0(const Function_14111AAA0& tOther);
    template <class T> __forceinline Function_14111AAA0(const T& tCall) { new (this) typename T::Call(tCall); }
    __forceinline ~Function_14111AAA0()
    {
        if (ICallable_14111AAA0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(&Tagged());
        }
    }
    __forceinline Tagged14005F1C0& Tagged() { return *(Tagged14005F1C0*)aStorage; }
    __forceinline ICallable_14111AAA0* Get() { return (*(unsigned char*)&Tagged().nValue & 1) ? (ICallable_14111AAA0*)(Tagged().nValue & ~1ull) : (ICallable_14111AAA0*)this; }
    __forceinline void operator()(Database_14111AAA0* pDatabase) { Get()->Invoke(pDatabase); }
};
// An array that owns its items.
template <class T> struct Array
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __forceinline T* begin() const { return pData; }
    __forceinline T* end() const { return pData + nSize; }
    __forceinline ~Array()
    {
        for (T* p = begin(), *pEnd = end(); p != pEnd; ++p)
            p->~T();
        if (!bNotOwned)
        {
            T* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Outer;
void sub_0000000141118C30(Outer* pOuter);   // 0x0000000141118C30
struct Entry_14111AAA0
{
    char pad00[0x20];
    int nKey;                               // 0x20
    unsigned long long tMessage[12];        // 0x28

    __forceinline ~Entry_14111AAA0() { sub_0000000141118C30((Outer*)this); }
};
struct Argument_141118ED0;
// The listeners of one kind of change.
struct Event_141118ED0
{
    char pad00[0x28];

    void Broadcast(Argument_141118ED0& tA, Argument_141118ED0& tB, int nC);   // 0x0000000141118ED0
};
struct Service_14111AAA0
{
    char pad000[0x168];
    Event_141118ED0 tEvent;                 // 0x168
    char pad001[0x2A8 - 0x190];
    char tContext[0x390 - 0x2A8];           // 0x2A8
    Database_14111AAA0* pDatabase;         // 0x390
    _RTL_SRWLOCK tLock;                     // 0x398

    __forceinline void Access(Function_14111AAA0&& fnAccess)
    {
        AcquireSRWLockExclusive(&tLock);
        fnAccess(pDatabase);
        ReleaseSRWLockExclusive(&tLock);
    }
};
extern void* g_00000001417BF670[];   // 0x00000001417BF670
struct Request_14111AAA0;
struct Collector_14111AAA0
{
    const void* const* pVtbl;               // 0x00
    Service_14111AAA0* pService;           // 0x08
    const Request_14111AAA0* pRequest;     // 0x10
    Array<Entry_14111AAA0>* pAdded;      // 0x18
};
struct UpdateCall_14111AAA0;
struct Update_14111AAA0
{
    typedef UpdateCall_14111AAA0 Call;

    Service_14111AAA0* pService;
    const Request_14111AAA0* pRequest;
    Array<Entry_14111AAA0>* pAdded;
};
struct UpdateCall_14111AAA0
{
    const void* const* pVtbl;
    Update_14111AAA0 tCall;

    __forceinline UpdateCall_14111AAA0(const Update_14111AAA0& t) : tCall(t) { pVtbl = g_00000001417BF670; }
};
struct Request_14111AAA0 { char pad00[8]; };
struct Handler_14111AAA0
{
    void* p00;                              // 0x00
    Service_14111AAA0* pService;                    // 0x08
    Request_14111AAA0 tRequest;                     // 0x10

    void sub_000000014111AAA0();
};
// Files the messages of the request and tells the listeners about the ones that were new.
// 0x000000014111AAA0
void Handler_14111AAA0::sub_000000014111AAA0()
{
    Array<Entry_14111AAA0> tAdded;
    alignas(16) const Update_14111AAA0 tUpdate = {pService, &tRequest, &tAdded};
    pService->Access(tUpdate);
    for (Entry_14111AAA0& tEntry : tAdded)
        pService->tEvent.Broadcast((Argument_141118ED0&)pService->tContext, (Argument_141118ED0&)tEntry.tMessage, tEntry.nKey);
}
