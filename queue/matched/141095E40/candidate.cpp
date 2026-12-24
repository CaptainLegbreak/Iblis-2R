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
struct Database_141095E40;
// What a stored function looks like from outside.
struct ICallable_141095E40
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Database_141095E40* pDatabase);
};
// Bit 0 set: the slot holds a pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Function_141095E40
{
    alignas(8) char aStorage[0x28];

    Function_141095E40(const Function_141095E40& tOther);
    template <class T> __forceinline Function_141095E40(const T& tCall) { new (this) typename T::Call(tCall); }
    __forceinline ~Function_141095E40()
    {
        if (ICallable_141095E40* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(&Tagged());
        }
    }
    __forceinline Tagged14005F1C0& Tagged() { return *(Tagged14005F1C0*)aStorage; }
    __forceinline ICallable_141095E40* Get() { return (*(unsigned char*)&Tagged().nValue & 1) ? (ICallable_141095E40*)(Tagged().nValue & ~1ull) : (ICallable_141095E40*)this; }
    __forceinline void operator()(Database_141095E40* pDatabase) { Get()->Invoke(pDatabase); }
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
extern const char g_00000001416E77F8[];   // 0x00000001416E77F8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Owner_141150430
{
    unsigned long long aWords[10];

    ~Owner_141150430();   // 0x0000000141150430
};
struct Base_141095E40
{
    const void* pVtbl;                      // 0x00

    __forceinline ~Base_141095E40() { pVtbl = g_000000014167F0C8; }
};
struct Unknown_141095E40
{
    void* p;

    __forceinline ~Unknown_141095E40() { sub_0000000140A02FE0(this); }
};
struct Id_141095E40 : Base_141095E40
{
    Unknown_141095E40 tUnknown;                     // 0x08
    unsigned long long nHas;                // 0x10
    unsigned long long n18;                 // 0x18
    int nKey;                               // 0x20

    __forceinline ~Id_141095E40() { pVtbl = g_00000001416E77F8; }
};
struct Entry_141095E40
{
    Id_141095E40 tId;                               // 0x00
    Owner_141150430 tMessage;               // 0x28
};
struct Argument_1410946E0;
// The listeners of one kind of change.
struct Event_1410946E0
{
    char pad00[0x28];

    void Broadcast(Argument_1410946E0& tA, Argument_1410946E0& tB, int nC);   // 0x00000001410946E0
};
struct Service_141095E40
{
    char pad000[0x208];
    Event_1410946E0 tEvent;                 // 0x208
    char pad001[0x2A8 - 0x230];
    char tContext[0x390 - 0x2A8];           // 0x2A8
    Database_141095E40* pDatabase;         // 0x390
    _RTL_SRWLOCK tLock;                     // 0x398

    __forceinline void Access(Function_141095E40&& fnAccess)
    {
        AcquireSRWLockExclusive(&tLock);
        fnAccess(pDatabase);
        ReleaseSRWLockExclusive(&tLock);
    }
};
extern void* g_00000001416D1FA0[];   // 0x00000001416D1FA0
struct Request_141095E40;
struct Collector_141095E40
{
    const void* const* pVtbl;               // 0x00
    Service_141095E40* pService;           // 0x08
    const Request_141095E40* pRequest;     // 0x10
    Array<Entry_141095E40>* pAdded;      // 0x18
};
struct UpdateCall_141095E40;
struct Update_141095E40
{
    typedef UpdateCall_141095E40 Call;

    Service_141095E40* pService;
    const Request_141095E40* pRequest;
    Array<Entry_141095E40>* pAdded;
};
struct UpdateCall_141095E40
{
    const void* const* pVtbl;
    Update_141095E40 tCall;

    __forceinline UpdateCall_141095E40(const Update_141095E40& t) : tCall(t) { pVtbl = g_00000001416D1FA0; }
};
struct Request_141095E40 { char pad00[8]; };
struct Handler_141095E40
{
    void* p00;                              // 0x00
    Service_141095E40* pService;                    // 0x08
    Request_141095E40 tRequest;                     // 0x10

    void sub_0000000141095E40();
};
// Files the messages of the request and tells the listeners about the ones that were new.
// 0x0000000141095E40
void Handler_141095E40::sub_0000000141095E40()
{
    Array<Entry_141095E40> tAdded;
    alignas(16) const Update_141095E40 tUpdate = {pService, &tRequest, &tAdded};
    pService->Access(tUpdate);
    for (Entry_141095E40& tEntry : tAdded)
        pService->tEvent.Broadcast((Argument_1410946E0&)pService->tContext, (Argument_1410946E0&)tEntry.tMessage, tEntry.tId.nKey);
}
