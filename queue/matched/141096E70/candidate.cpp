struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Database_141096E70;
// What a stored function looks like from outside.
struct ICallable_141096E70
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Database_141096E70* pDatabase);
};
// Bit 0 set: the slot holds a pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Function_141096E70
{
    alignas(8) char aStorage[0x28];

    Function_141096E70(const Function_141096E70& tOther);
    template <class T> __forceinline Function_141096E70(const T& tCall) { new (this) typename T::Call(tCall); }
    __forceinline ~Function_141096E70()
    {
        if (ICallable_141096E70* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(&Tagged());
        }
    }
    __forceinline Tagged14005F1C0& Tagged() { return *(Tagged14005F1C0*)aStorage; }
    __forceinline ICallable_141096E70* Get() { return (*(unsigned char*)&Tagged().nValue & 1) ? (ICallable_141096E70*)(Tagged().nValue & ~1ull) : (ICallable_141096E70*)this; }
    __forceinline void operator()(Database_141096E70* pDatabase) { Get()->Invoke(pDatabase); }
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
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Message_141096E70
{
    const void* const* pVtbl;               // 0x00
    char pad08[0x10];                       // 0x08
    unsigned long long nId;                 // 0x18
    char pad20[0x38];                       // 0x20

    __forceinline ~Message_141096E70() { (*reinterpret_cast<void* (*const*)(Message_141096E70*, unsigned int)>(pVtbl))(this, 0); }
};
struct Argument_14106F9F0;
// The listeners of one kind of change.
struct Event_14106F9F0
{
    char pad00[0x28];

    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};
struct Service_141096E70
{
    char pad000[0x28];
    Event_14106F9F0 tEvent;                 // 0x028
    char pad001[0x2A8 - 0x50];
    char tContext[0x390 - 0x2A8];           // 0x2A8
    Database_141096E70* pDatabase;         // 0x390
    _RTL_SRWLOCK tLock;                     // 0x398

    void sub_0000000141091BB0(unsigned long long nId);   // 0x0000000141091BB0
    __forceinline void Access(Function_141096E70&& fnAccess)
    {
        AcquireSRWLockExclusive(&tLock);
        fnAccess(pDatabase);
        ReleaseSRWLockExclusive(&tLock);
    }
};
extern void* g_00000001416D2180[];   // 0x00000001416D2180
struct Request_141096E70;
struct Collector_141096E70
{
    const void* const* pVtbl;               // 0x00
    Service_141096E70* pService;           // 0x08
    const Request_141096E70* pRequest;     // 0x10
    Array<Message_141096E70>* pAdded;      // 0x18
};
struct UpdateCall_141096E70;
struct Update_141096E70
{
    typedef UpdateCall_141096E70 Call;

    Service_141096E70* pService;
    const Request_141096E70* pRequest;
    Array<Message_141096E70>* pAdded;
};
struct UpdateCall_141096E70
{
    const void* const* pVtbl;
    Update_141096E70 tCall;

    __forceinline UpdateCall_141096E70(const Update_141096E70& t) : tCall(t) { pVtbl = g_00000001416D2180; }
};
struct Request_141096E70 { char pad00[8]; };
struct Handler_141096E70
{
    void* p00;                              // 0x00
    Service_141096E70* pService;                    // 0x08
    Request_141096E70 tRequest;                     // 0x10

    void sub_0000000141096E70();
};
// Files the messages of the request and tells the listeners about the ones that were new.
// 0x0000000141096E70
void Handler_141096E70::sub_0000000141096E70()
{
    Array<Message_141096E70> tAdded;
    alignas(16) const Update_141096E70 tUpdate = {pService, &tRequest, &tAdded};
    pService->Access(tUpdate);
    for (Message_141096E70& tMessage : tAdded)
    {
        pService->sub_0000000141091BB0(tMessage.nId);
        pService->tEvent.Broadcast((Argument_14106F9F0&)pService->tContext, (Argument_14106F9F0&)tMessage);
    }
}
