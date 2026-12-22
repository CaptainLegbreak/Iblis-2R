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
struct Database_14111B520;
// What a stored function looks like from outside.
struct ICallable_14111B520
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Database_14111B520* pDatabase);
};
// Bit 0 set: the slot holds a pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Function_14111B520
{
    alignas(8) char aStorage[0x28];

    Function_14111B520(const Function_14111B520& tOther);
    template <class T> __forceinline Function_14111B520(const T& tCall) { new (this) typename T::Call(tCall); }
    __forceinline ~Function_14111B520()
    {
        if (ICallable_14111B520* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(&Tagged());
        }
    }
    __forceinline Tagged14005F1C0& Tagged() { return *(Tagged14005F1C0*)aStorage; }
    __forceinline ICallable_14111B520* Get() { return (*(unsigned char*)&Tagged().nValue & 1) ? (ICallable_14111B520*)(Tagged().nValue & ~1ull) : (ICallable_14111B520*)this; }
    __forceinline void operator()(Database_14111B520* pDatabase) { Get()->Invoke(pDatabase); }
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
struct Message_14111B520
{
    const void* const* pVtbl;               // 0x00
    char pad08[0x10];                       // 0x08
    unsigned long long nId;                 // 0x18
    char pad20[0x38];                       // 0x20

    __forceinline ~Message_14111B520() { (*reinterpret_cast<void* (*const*)(Message_14111B520*, unsigned int)>(pVtbl))(this, 0); }
};
struct Argument_1410F3CD0;
// The listeners of one kind of change.
struct Event_1410F3CD0
{
    char pad00[0x28];

    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};
struct Service_14111B520
{
    char pad000[0x28];
    Event_1410F3CD0 tEvent;                 // 0x028
    char pad001[0x2A8 - 0x50];
    char tContext[0x390 - 0x2A8];           // 0x2A8
    Database_14111B520* pDatabase;         // 0x390
    _RTL_SRWLOCK tLock;                     // 0x398

    void sub_0000000141116150(unsigned long long nId);   // 0x0000000141116150
    __forceinline void Access(Function_14111B520&& fnAccess)
    {
        AcquireSRWLockExclusive(&tLock);
        fnAccess(pDatabase);
        ReleaseSRWLockExclusive(&tLock);
    }
};
extern void* g_00000001417BF7F0[];   // 0x00000001417BF7F0
struct Request_14111B520;
struct Collector_14111B520
{
    const void* const* pVtbl;               // 0x00
    Service_14111B520* pService;           // 0x08
    const Request_14111B520* pRequest;     // 0x10
    Array<Message_14111B520>* pAdded;      // 0x18
};
struct UpdateCall_14111B520;
struct Update_14111B520
{
    typedef UpdateCall_14111B520 Call;

    Service_14111B520* pService;
    const Request_14111B520* pRequest;
    Array<Message_14111B520>* pAdded;
};
struct UpdateCall_14111B520
{
    const void* const* pVtbl;
    Update_14111B520 tCall;

    __forceinline UpdateCall_14111B520(const Update_14111B520& t) : tCall(t) { pVtbl = g_00000001417BF7F0; }
};
struct Request_14111B520 { char pad00[8]; };
struct Handler_14111B520
{
    void* p00;                              // 0x00
    Service_14111B520* pService;                    // 0x08
    Request_14111B520 tRequest;                     // 0x10

    void sub_000000014111B520();
};
// Files the messages of the request and tells the listeners about the ones that were new.
// 0x000000014111B520
void Handler_14111B520::sub_000000014111B520()
{
    Array<Message_14111B520> tAdded;
    alignas(16) const Update_14111B520 tUpdate = {pService, &tRequest, &tAdded};
    pService->Access(tUpdate);
    for (Message_14111B520& tMessage : tAdded)
    {
        pService->sub_0000000141116150(tMessage.nId);
        pService->tEvent.Broadcast((Argument_1410F3CD0&)pService->tContext, (Argument_1410F3CD0&)tMessage);
    }
}
