
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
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
__forceinline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Database_14111B2C0;
// What a stored function looks like from outside.
struct ICallable_14111B2C0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Database_14111B2C0* pDatabase);
};
// Bit 0 set: the slot holds a pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Function_14111B2C0
{
    alignas(8) char aStorage[0x28];

    Function_14111B2C0(const Function_14111B2C0& tOther);
    template <class T> __forceinline Function_14111B2C0(const T& tCall) { new (this) typename T::Call(tCall); }
    __forceinline ~Function_14111B2C0()
    {
        if (ICallable_14111B2C0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(&Tagged());
        }
    }
    __forceinline Tagged14005F1C0& Tagged() { return *(Tagged14005F1C0*)aStorage; }
    __forceinline ICallable_14111B2C0* Get() { return (*(unsigned char*)&Tagged().nValue & 1) ? (ICallable_14111B2C0*)(Tagged().nValue & ~1ull) : (ICallable_14111B2C0*)this; }
    __forceinline void operator()(Database_14111B2C0* pDatabase) { Get()->Invoke(pDatabase); }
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
            T* o_pOld = pData;
            T*& pOld = o_pOld;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
extern const char g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Base_14111B2C0
{
    const void* pVtbl;                      // 0x00

    __forceinline ~Base_14111B2C0() { pVtbl = g_000000014176C5F0; }
};
struct Unknown_14111B2C0
{
    void* p;

    __forceinline ~Unknown_14111B2C0() { sub_0000000140A7CCF0(this); }
};
struct Id_14111B2C0 : Base_14111B2C0
{
    Unknown_14111B2C0 tUnknown;                     // 0x08
    union                                   // 0x10
    {
        unsigned long long nHas;
        unsigned int nHasBits;
    };
    int nValue;                             // 0x18

    __forceinline Id_14111B2C0() { pVtbl = g_00000001417CBD98; tUnknown.p = nullptr; nHas = 0; } 
    __forceinline ~Id_14111B2C0() { pVtbl = g_00000001417CBD98; }
    __forceinline void set_value(int n) { nHasBits |= 1; nValue = n; }
};
__forceinline Id_14111B2C0 MakeId(int n) { Id_14111B2C0 t; t.set_value(n); return t; }
struct Argument_1410F3CD0;
// The listeners of one kind of change.
struct Event_1410F3CD0
{
    char pad00[0x28];

    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};
struct Service_14111B2C0
{

    char pad000[0xC8];
    Event_1410F3CD0 tEvent;                 // 0x0C8
    char pad001[0x2A8 - 0xF0];
    char tContext[0x390 - 0x2A8];           // 0x2A8
    Database_14111B2C0* pDatabase;         // 0x390
    _RTL_SRWLOCK tLock;                     // 0x398

    void sub_0000000141116510(Par_E<unsigned long long> nId);   // 0x0000000141116510
// iblis: differs the argument is passed as a small class
    __forceinline void Removed(int n) { Id_14111B2C0 tId; tId.set_value(n); tEvent.Broadcast((Argument_1410F3CD0&)tContext, (Argument_1410F3CD0&)tId); }
    __forceinline void RemovedAll(unsigned long long n) { Id_14111B2C0 tId; tId.set_value((int)n); tEvent.Broadcast((Argument_1410F3CD0&)tContext, (Argument_1410F3CD0&)tId); sub_0000000141116510(n); }
    __forceinline void Access(Function_14111B2C0&& fnAccess)
    {
        AcquireSRWLockExclusive(&tLock);
        fnAccess(pDatabase);
        ReleaseSRWLockExclusive(&tLock);
    }
};
extern void* g_00000001417BF400[];   // 0x00000001417BF400
struct Request_14111B2C0;
struct Collector_14111B2C0
{
    const void* const* pVtbl;               // 0x00
    Service_14111B2C0* pService;           // 0x08
    const Request_14111B2C0* pRequest;     // 0x10
    Array<unsigned long long>* pRemoved;      // 0x18
};
struct UpdateCall_14111B2C0;
struct Update_14111B2C0
{
    typedef UpdateCall_14111B2C0 Call;

    Service_14111B2C0* pService;
    const Request_14111B2C0* pRequest;
    Array<unsigned long long>* pRemoved;
};
struct UpdateCall_14111B2C0
{
    const void* const* pVtbl;
    Update_14111B2C0 tCall;

    __forceinline UpdateCall_14111B2C0(const Update_14111B2C0& t) : tCall(t) { pVtbl = g_00000001417BF400; }
};
struct Request_14111B2C0 { char pad00[8]; };
struct Handler_14111B2C0
{
    void* p00;                              // 0x00
    Service_14111B2C0* pService;                    // 0x08
    Request_14111B2C0 tRequest;                     // 0x10

    __forceinline void Collect(Array<unsigned long long>& tOut) { alignas(16) const Update_14111B2C0 tUpdate = {pService, &tRequest, &tOut}; pService->Access(tUpdate); }
    __forceinline Array<unsigned long long> CollectBy() { Array<unsigned long long> tOut; alignas(16) const Update_14111B2C0 tUpdate = {pService, &tRequest, &tOut}; pService->Access(tUpdate); return tOut; }
    __forceinline void Notify(int n) { Id_14111B2C0 tId; tId.set_value(n); pService->tEvent.Broadcast((Argument_1410F3CD0&)pService->tContext, (Argument_1410F3CD0&)tId); }
    __forceinline void NotifyRef(const unsigned long long& n) { Id_14111B2C0 tId; tId.set_value((int)n); pService->tEvent.Broadcast((Argument_1410F3CD0&)pService->tContext, (Argument_1410F3CD0&)tId); pService->sub_0000000141116510(n); }
    __forceinline void Tell(Array<unsigned long long>& tAll) { for (unsigned long long& nId : tAll) { Id_14111B2C0 tId; tId.set_value((int)nId); pService->tEvent.Broadcast((Argument_1410F3CD0&)pService->tContext, (Argument_1410F3CD0&)tId); pService->sub_0000000141116510(nId); } }
    void sub_000000014111B2C0();
};
// Takes the entries the request names out and tells the listeners about each one.
// 0x000000014111B2C0
void Handler_14111B2C0::sub_000000014111B2C0()
{
    alignas(16) Array<unsigned long long> tRemoved;
    alignas(16) const Update_14111B2C0 tUpdate = {pService, &tRequest, &tRemoved}; pService->Access(tUpdate);
    for (unsigned long long& nId : tRemoved)
    {
        Id_14111B2C0 tId; tId.set_value((int)nId); pService->tEvent.Broadcast((Argument_1410F3CD0&)pService->tContext, (Argument_1410F3CD0&)tId); pService->sub_0000000141116510(nId);
    }
}
