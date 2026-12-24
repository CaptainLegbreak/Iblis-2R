// iblis: std:c++17
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
#include <new>
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pVariable);

extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Message_00000001410F2100
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits;                          // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    __forceinline Message_00000001410F2100(const Message_00000001410F2100& tOther) : pVtbl(g_00000001416DE220), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        n20 = 0;
        n1C = 0;
        memset(&aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001410F2100& tFrom);   // 0x00000001410F2100
};

struct Message_0000000141118C70
{
    void** pVtable;                             // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Message_0000000141118C70(const Message_0000000141118C70& tOther) : pVtable((void**)((char*)((const char*)g_00000001416E0F88))), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
};

struct Payload_1412F4B00
{
    void* aData[5];

    Payload_1412F4B00(Payload_1412F4B00&& o);   // 0x00000001400660D0
};

struct Sender_141084C10;
struct Object_141084DB0;
void sub_0000000141084DB0(Object_141084DB0* pObject);   // 0x0000000141084DB0

// The call's captures: the sender and what the job works on, last the moved callback.
struct Bound_14108B540
{
    Sender_141084C10* pSender;
    Message_00000001410F2100 tFirst;
    Message_0000000141118C70 tSecond;
    Message_00000001410F2100 tThird;
    bool bValue;
    Payload_1412F4B00 tPayload;

    __forceinline Bound_14108B540(Sender_141084C10* pNewSender, const Message_00000001410F2100& tNewFirst, const Message_0000000141118C70& tNewSecond, const Message_00000001410F2100& tNewThird, bool tNewValue, Payload_1412F4B00&& tNewPayload)
        : pSender(pNewSender), tFirst(tNewFirst), tSecond(tNewSecond), tThird(tNewThird), bValue(tNewValue), tPayload(static_cast<Payload_1412F4B00&&>(tNewPayload)) {}
    __forceinline ~Bound_14108B540() { sub_0000000141084DB0((Object_141084DB0*)this); }
};

struct Impl_14108B540
{
    void* pVtbl;
    Bound_14108B540 tBound;

    Impl_14108B540(Bound_14108B540&& t);   // 0x000000014108B540
};

struct Held_141084C10
{
    virtual void Destroy(unsigned int nFlags);
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_141084C10
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Held_141084C10* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Held_141084C10*)(nValue & ~1ull) : (Held_141084C10*)this;
    }
    template <class Impl, class Callable>
    Function_141084C10(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : sub_0000000140B3AC60()->Allocate(sizeof(Impl), 0x10);
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_141084C10()
    {
        Held_141084C10* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0
struct Queue_141084C10
{
    void* pUnknown00;                       // 0x00
    unsigned char tJobs[0x20];              // 0x08
    _RTL_SRWLOCK tLock;                     // 0x28
    _RTL_CONDITION_VARIABLE tWake;          // 0x30
};

struct Sender_141084C10
{
    void* pUnknown00;                       // 0x00
    Queue_141084C10* pQueue;                // 0x08

    void Post(const Message_00000001410F2100& tFirst, const Message_0000000141118C70& tSecond, const Message_00000001410F2100& tThird, bool bValue, Payload_1412F4B00&& tPayload);
};

// Queues a call with copies of the messages and the moved callback on the sender's queue, under the queue's lock,
// and wakes one waiting worker.
// 0x0000000141084C10
void Sender_141084C10::Post(const Message_00000001410F2100& tFirst, const Message_0000000141118C70& tSecond, const Message_00000001410F2100& tThird, bool bValue, Payload_1412F4B00&& tPayload)
{
    Function_141084C10 tJob((Impl_14108B540*)nullptr, Bound_14108B540(this, tFirst, tSecond, tThird, bValue, static_cast<Payload_1412F4B00&&>(tPayload)));
    Queue_141084C10* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    void* pSlot = sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs);
    *(unsigned long long*)pSlot = 1;
    sub_000000014007FF80((unsigned long long*)pSlot, &tJob.nValue);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
