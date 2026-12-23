// iblis: std:c++17
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
#include <new>
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pVariable);

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Message_00000001411765B0
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits;                          // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    __forceinline Message_00000001411765B0(const Message_00000001411765B0& tOther) : pVtbl(g_00000001417CBF80), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        n20 = 0;
        n1C = 0;
        memset(&aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001411765B0& tFrom);   // 0x00000001411765B0
};

struct Message_000000014119D330
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Message_000000014119D330(const Message_000000014119D330& tOther) : pVtable((void**)((char*)((const char*)g_00000001417CE390))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
};

struct Payload_1413832F0
{
    void* aData[5];

    Payload_1413832F0(Payload_1413832F0&& o);   // 0x000000014006B8F0
};

struct Sender_141108FD0;
struct Object_141109170;
void sub_0000000141109170(Object_141109170* pObject);   // 0x0000000141109170

// The call's captures: the sender and what the job works on, last the moved callback.
struct Bound_14110F920
{
    Sender_141108FD0* pSender;
    Message_00000001411765B0 tFirst;
    Message_000000014119D330 tSecond;
    Message_00000001411765B0 tThird;
    bool bValue;
    Payload_1413832F0 tPayload;

    __forceinline Bound_14110F920(Sender_141108FD0* pNewSender, const Message_00000001411765B0& tNewFirst, const Message_000000014119D330& tNewSecond, const Message_00000001411765B0& tNewThird, bool tNewValue, Payload_1413832F0&& tNewPayload)
        : pSender(pNewSender), tFirst(tNewFirst), tSecond(tNewSecond), tThird(tNewThird), bValue(tNewValue), tPayload(static_cast<Payload_1413832F0&&>(tNewPayload)) {}
    __forceinline ~Bound_14110F920() { sub_0000000141109170((Object_141109170*)this); }
};

struct Impl_14110F920
{
    void* pVtbl;
    Bound_14110F920 tBound;

    Impl_14110F920(Bound_14110F920&& t);   // 0x000000014110F920
};

struct Held_141108FD0
{
    virtual void Destroy(unsigned int nFlags);
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_141108FD0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Held_141108FD0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Held_141108FD0*)(nValue & ~1ull) : (Held_141108FD0*)this;
    }
    template <class Impl, class Callable>
    Function_141108FD0(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : sub_0000000140BB4BD0()->Allocate(sizeof(Impl), 0x10);
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_141108FD0()
    {
        Held_141108FD0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0
struct Queue_141108FD0
{
    void* pUnknown00;                       // 0x00
    unsigned char tJobs[0x20];              // 0x08
    _RTL_SRWLOCK tLock;                     // 0x28
    _RTL_CONDITION_VARIABLE tWake;          // 0x30
};

struct Sender_141108FD0
{
    void* pUnknown00;                       // 0x00
    Queue_141108FD0* pQueue;                // 0x08

    void Post(const Message_00000001411765B0& tFirst, const Message_000000014119D330& tSecond, const Message_00000001411765B0& tThird, bool bValue, Payload_1413832F0&& tPayload);
};

// Queues a call with copies of the messages and the moved callback on the sender's queue, under the queue's lock,
// and wakes one waiting worker.
// 0x0000000141108FD0
void Sender_141108FD0::Post(const Message_00000001411765B0& tFirst, const Message_000000014119D330& tSecond, const Message_00000001411765B0& tThird, bool bValue, Payload_1413832F0&& tPayload)
{
    Function_141108FD0 tJob((Impl_14110F920*)nullptr, Bound_14110F920(this, tFirst, tSecond, tThird, bValue, static_cast<Payload_1413832F0&&>(tPayload)));
    Queue_141108FD0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    void* pSlot = sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs);
    *(unsigned long long*)pSlot = 1;
    sub_000000014008F8C0((unsigned long long*)pSlot, &tJob.nValue);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
