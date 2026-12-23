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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    unsigned long long nBuffer0, nBuffer1;               // 0x18

    __forceinline String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
};

struct Storage_1400781C0
{
    unsigned long long aWords[5];
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct ICallable_141112C80
{
    virtual void Destroy(int nFlags);
};

inline void* AllocCallable_141112C80(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

// A callable of any type, held in place or on the heap (bit 0 set).
struct CapturedFunction_141112C80
{
    unsigned long long nWord;
    unsigned long long nWord1, nWord2, nWord3, nWord4;

    __forceinline CapturedFunction_141112C80(const CapturedFunction_141112C80& tOther)
    {
        nWord = 1;
        sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<CapturedFunction_141112C80*>(&tOther)));
    }
    __forceinline CapturedFunction_141112C80(CapturedFunction_141112C80&& tOther)
    {
        nWord = 1;
        sub_000000014008F8C0(&nWord, &tOther.nWord);
    }
    template <typename Callable, typename Functor>
    __forceinline CapturedFunction_141112C80(Callable*, Functor&& tFunctor)
    {
        nWord = 1;
        void* pMemory = AllocCallable_141112C80(sizeof(Callable));
        if (pMemory != this)
            nWord = (unsigned long long)pMemory | 1;
        new (pMemory) Callable(static_cast<Functor&&>(tFunctor));
    }
    __forceinline ~CapturedFunction_141112C80()
    {
        ICallable_141112C80* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<ICallable_141112C80*>(nWord & ~1ull)
            : reinterpret_cast<ICallable_141112C80*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Function_141112C80
{
    alignas(8) char aStorage[0x28];

    __forceinline unsigned long long& Word() { return *reinterpret_cast<unsigned long long*>(aStorage); }

    __forceinline Function_141112C80(const Function_141112C80& tOther)
    {
        Word() = 1;
        sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<Function_141112C80*>(&tOther)));
    }
    __forceinline Function_141112C80(Function_141112C80&& tOther)
    {
        Word() = 1;
        sub_000000014008F8C0(&Word(), &tOther.Word());
    }
    template <typename Callable, typename Functor>
    __forceinline Function_141112C80(Callable*, Functor&& tFunctor)
    {
        Word() = 1;
        void* pMemory = AllocCallable_141112C80(sizeof(Callable));
        if (pMemory != this)
            Word() = (unsigned long long)pMemory | 1;
        new (pMemory) Callable(static_cast<Functor&&>(tFunctor));
    }
    __forceinline ~Function_141112C80()
    {
        ICallable_141112C80* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<ICallable_141112C80*>(Word() & ~1ull)
            : reinterpret_cast<ICallable_141112C80*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Error_141112C80
{
    int nCode;                  // 0x00
    String_140035890 sDetail;   // 0x08

    __forceinline Error_141112C80(const Error_141112C80& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

struct RepeatedPtrField_141243590
{
    void** elements_;
    int current_size_;
    int allocated_size_;
    int total_size_;
};
struct Message_000000014123F4B0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    RepeatedPtrField_141243590 f_18;
    unsigned long long f_30;
    void MergeFrom(const Message_000000014123F4B0& from);   // 0x000000014123F4B0
};

extern void* g_00000001417E4400[];   // 0x00000001417E4400

// the reply: a repeated sub-message and a 64-bit field
struct MessageBase_141112C80
{
    const void* pVtbl;              // 0x00

    __forceinline MessageBase_141112C80(const void* pVtbl_) : pVtbl(pVtbl_) {}
};
struct Response_141112C80 : MessageBase_141112C80
{
    void* pUnknown;                 // 0x08
    unsigned int aHasBits;       // 0x10
    int nCachedSize;                // 0x14
    void** ppItems;                 // 0x18
    int nItems;                     // 0x20
    int nAllocated;                 // 0x24
    int nTotal;                     // 0x28
    unsigned long long nField2;     // 0x30

    __forceinline Response_141112C80(const Response_141112C80& tOther) 
        : MessageBase_141112C80((const char*)g_00000001417E4400), pUnknown(0), ppItems(0), nItems(0), nAllocated(0), nTotal(0)
    {
        nCachedSize = 0;
        nField2 = 0;
        memset(&aHasBits, 0, sizeof(aHasBits));
        reinterpret_cast<Message_000000014123F4B0*>(this)->MergeFrom(reinterpret_cast<const Message_000000014123F4B0&>(tOther));
    }
};

struct Owner_141112C80;

// what the queued call captures
struct Capture_141112C80
{
    Error_141112C80 tError;         // 0x00
    Owner_141112C80* pOwner;        // 0x30
    CapturedFunction_141112C80 fnDone;      // 0x38
    Response_141112C80 tResponse;   // 0x60

    __forceinline Capture_141112C80(const Error_141112C80& tError_, Owner_141112C80* pOwner_, const Function_141112C80& fnDone_,
                                    const Response_141112C80& tResponse_)
        : tError(tError_), pOwner(pOwner_), fnDone(reinterpret_cast<const CapturedFunction_141112C80&>(fnDone_)), tResponse(tResponse_)
    {
    }
    __forceinline Capture_141112C80(Capture_141112C80&& tOther)
        : tError(tOther.tError), pOwner(tOther.pOwner), fnDone(static_cast<CapturedFunction_141112C80&&>(tOther.fnDone)),
          tResponse(tOther.tResponse)
    {
    }
    ~Capture_141112C80();   // 0x0000000141113210
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF4F0[];   // 0x00000001417BF4F0

struct CallableBase_141112C80
{
    void* pVtbl;

    __forceinline CallableBase_141112C80() { pVtbl = g_0000000141717548; }
};
struct Callable_141112C80 : CallableBase_141112C80
{
    Capture_141112C80 tCapture;     // 0x08

    __forceinline Callable_141112C80(Capture_141112C80&& tOther) : tCapture(static_cast<Capture_141112C80&&>(tOther))
    {
        pVtbl = g_00000001417BF4F0;
    }
};

struct Array_C2D740;
void sub_0000000140C2D740(Array_C2D740* pArray, unsigned long long nCapacity);   // 0x0000000140C2D740

struct Array_141112C80
{
    Function_141112C80* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(const Function_141112C80& fn)
    {
        if (nSize == nCapacity)
            sub_0000000140C2D740(reinterpret_cast<Array_C2D740*>(this), nCapacity + 1);
        new (pData + nSize) Function_141112C80(fn);
        ++nSize;
    }
};

struct Owner_141112C80
{
    char unk0x00[0x3B8];
    _RTL_SRWLOCK tLock;             // 0x3B8
    Array_141112C80 aCallbacks;     // 0x3C0

    void sub_0000000141112C80(const Error_141112C80& tError, const Response_141112C80& tResponse, Function_141112C80 fnDone);
};

// 0x0000000141112C80
void Owner_141112C80::sub_0000000141112C80(const Error_141112C80& tError, const Response_141112C80& tResponse, Function_141112C80 fnDone)
{
    Function_141112C80 fnCall((Callable_141112C80*)nullptr, Capture_141112C80(tError, this, fnDone, tResponse));
    AcquireSRWLockExclusive(&tLock);
    aCallbacks.PushBack(fnCall);
    ReleaseSRWLockExclusive(&tLock);
}
