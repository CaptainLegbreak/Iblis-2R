// Queues a finished request on the owner's callback list: the error, the reply and the caller's callback are captured
// in a callable, which is pushed under the list's lock.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#include <new>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    unsigned long long nBuffer0, nBuffer1;               // 0x18

    __forceinline String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
};

struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct ICallable_14108E8E0
{
    virtual void Destroy(int nFlags);
};

inline void* AllocCallable_14108E8E0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

// A callable of any type, held in place or on the heap (bit 0 set).
struct CapturedFunction_14108E8E0
{
    unsigned long long nWord;
    unsigned long long nWord1, nWord2, nWord3, nWord4;

    __forceinline CapturedFunction_14108E8E0(const CapturedFunction_14108E8E0& tOther)
    {
        nWord = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<CapturedFunction_14108E8E0*>(&tOther)));
    }
    __forceinline CapturedFunction_14108E8E0(CapturedFunction_14108E8E0&& tOther)
    {
        nWord = 1;
        sub_000000014007FF80(&nWord, &tOther.nWord);
    }
    template <typename Callable, typename Functor>
    __forceinline CapturedFunction_14108E8E0(Callable*, Functor&& tFunctor)
    {
        nWord = 1;
        void* pMemory = AllocCallable_14108E8E0(sizeof(Callable));
        if (pMemory != this)
            nWord = (unsigned long long)pMemory | 1;
        new (pMemory) Callable(static_cast<Functor&&>(tFunctor));
    }
    __forceinline ~CapturedFunction_14108E8E0()
    {
        ICallable_14108E8E0* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<ICallable_14108E8E0*>(nWord & ~1ull)
            : reinterpret_cast<ICallable_14108E8E0*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Function_14108E8E0
{
    alignas(8) char aStorage[0x28];

    __forceinline unsigned long long& Word() { return *reinterpret_cast<unsigned long long*>(aStorage); }

    __forceinline Function_14108E8E0(const Function_14108E8E0& tOther)
    {
        Word() = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Function_14108E8E0*>(&tOther)));
    }
    __forceinline Function_14108E8E0(Function_14108E8E0&& tOther)
    {
        Word() = 1;
        sub_000000014007FF80(&Word(), &tOther.Word());
    }
    template <typename Callable, typename Functor>
    __forceinline Function_14108E8E0(Callable*, Functor&& tFunctor)
    {
        Word() = 1;
        void* pMemory = AllocCallable_14108E8E0(sizeof(Callable));
        if (pMemory != this)
            Word() = (unsigned long long)pMemory | 1;
        new (pMemory) Callable(static_cast<Functor&&>(tFunctor));
    }
    __forceinline ~Function_14108E8E0()
    {
        ICallable_14108E8E0* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<ICallable_14108E8E0*>(Word() & ~1ull)
            : reinterpret_cast<ICallable_14108E8E0*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Error_14108E8E0
{
    int nCode;                  // 0x00
    String_1400357E0 sDetail;   // 0x08

    __forceinline Error_14108E8E0(const Error_14108E8E0& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

struct RepeatedPtrField_1411BEBF0
{
    void** elements_;
    int current_size_;
    int allocated_size_;
    int total_size_;
};
struct Message_00000001411BAC40
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    RepeatedPtrField_1411BEBF0 f_18;
    unsigned long long f_30;
    void MergeFrom(const Message_00000001411BAC40& from);   // 0x00000001411BAC40
};

extern void* g_00000001416F6E58[];   // 0x00000001416F6E58

// the reply: a repeated sub-message and a 64-bit field
struct MessageBase_14108E8E0
{
    const void* pVtbl;              // 0x00

    __forceinline MessageBase_14108E8E0(const void* pVtbl_) : pVtbl(pVtbl_) {}
};
struct Response_14108E8E0 : MessageBase_14108E8E0
{
    void* pUnknown;                 // 0x08
    unsigned int aHasBits;       // 0x10
    int nCachedSize;                // 0x14
    void** ppItems;                 // 0x18
    int nItems;                     // 0x20
    int nAllocated;                 // 0x24
    int nTotal;                     // 0x28
    unsigned long long nField2;     // 0x30

    __forceinline Response_14108E8E0(const Response_14108E8E0& tOther) 
        : MessageBase_14108E8E0((const char*)g_00000001416F6E58), pUnknown(0), ppItems(0), nItems(0), nAllocated(0), nTotal(0)
    {
        nCachedSize = 0;
        nField2 = 0;
        memset(&aHasBits, 0, sizeof(aHasBits));
        reinterpret_cast<Message_00000001411BAC40*>(this)->MergeFrom(reinterpret_cast<const Message_00000001411BAC40&>(tOther));
    }
};

struct Owner_14108E8E0;

// what the queued call captures
struct Capture_14108E8E0
{
    Error_14108E8E0 tError;         // 0x00
    Owner_14108E8E0* pOwner;        // 0x30
    CapturedFunction_14108E8E0 fnDone;      // 0x38
    Response_14108E8E0 tResponse;   // 0x60

    __forceinline Capture_14108E8E0(const Error_14108E8E0& tError_, Owner_14108E8E0* pOwner_, const Function_14108E8E0& fnDone_,
                                    const Response_14108E8E0& tResponse_)
        : tError(tError_), pOwner(pOwner_), fnDone(reinterpret_cast<const CapturedFunction_14108E8E0&>(fnDone_)), tResponse(tResponse_)
    {
    }
    __forceinline Capture_14108E8E0(Capture_14108E8E0&& tOther)
        : tError(tOther.tError), pOwner(tOther.pOwner), fnDone(static_cast<CapturedFunction_14108E8E0&&>(tOther.fnDone)),
          tResponse(tOther.tResponse)
    {
    }
    ~Capture_14108E8E0();   // 0x000000014108EE40
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2060[];   // 0x00000001416D2060

struct CallableBase_14108E8E0
{
    void* pVtbl;

    __forceinline CallableBase_14108E8E0() { pVtbl = g_000000014162B7F8; }
};
struct Callable_14108E8E0 : CallableBase_14108E8E0
{
    Capture_14108E8E0 tCapture;     // 0x08

    __forceinline Callable_14108E8E0(Capture_14108E8E0&& tOther) : tCapture(static_cast<Capture_14108E8E0&&>(tOther))
    {
        pVtbl = g_00000001416D2060;
    }
};

struct Array_C2D740;
void sub_0000000140BB2850(Array_C2D740* pArray, unsigned long long nCapacity);   // 0x0000000140BB2850

struct Array_14108E8E0
{
    Function_14108E8E0* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(const Function_14108E8E0& fn)
    {
        if (nSize == nCapacity)
            sub_0000000140BB2850(reinterpret_cast<Array_C2D740*>(this), nCapacity + 1);
        new (pData + nSize) Function_14108E8E0(fn);
        ++nSize;
    }
};

struct Owner_14108E8E0
{
    char unk0x00[0x3B8];
    _RTL_SRWLOCK tLock;             // 0x3B8
    Array_14108E8E0 aCallbacks;     // 0x3C0

    void sub_000000014108E8E0(const Error_14108E8E0& tError, const Response_14108E8E0& tResponse, Function_14108E8E0 fnDone);
};

// 0x000000014108E8E0
void Owner_14108E8E0::sub_000000014108E8E0(const Error_14108E8E0& tError, const Response_14108E8E0& tResponse, Function_14108E8E0 fnDone)
{
    Function_14108E8E0 fnCall((Callable_14108E8E0*)nullptr, Capture_14108E8E0(tError, this, fnDone, tResponse));
    AcquireSRWLockExclusive(&tLock);
    aCallbacks.PushBack(fnCall);
    ReleaseSRWLockExclusive(&tLock);
}
