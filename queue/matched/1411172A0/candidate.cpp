// 0x00000001411172A0  registers a friends listener callback: binds the owner and a message copy, queues it under the lock
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"

namespace google {
namespace protobuf {
class UnknownFieldSet
{
public:
    inline UnknownFieldSet() : fields_(NULL) {}
    __declspec(noalias) ~UnknownFieldSet();   // 0x0000000140A7CCF0

private:
    void* fields_;
};
}  // namespace protobuf
}  // namespace google

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0*);   // 0x000000014005F1C0
struct Storage_1400781C0 { unsigned long long aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0*, Storage_1400781C0*);   // 0x00000001400781C0
struct Array_C2D740;
void sub_0000000140C2D740(Array_C2D740*, unsigned long long);   // 0x0000000140C2D740
struct Array_140724520;
__declspec(noalias) void sub_0000000140724520(Array_140724520*);   // 0x0000000140724520


struct Array_140724520
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nCapacity;                          // 0x10

    Array_140724520() : ppData(nullptr), nSize(0), nCount(0), nCapacity(0) {}
    ~Array_140724520() { sub_0000000140724520(this); }
};

// The typed MergeFrom, under the name its own unit gives the message.
struct Message_0000000141246CC0
{
    // noalias (here and on the two destructors' callees) is non-original: the link saw that none of them keeps its argument.
    __declspec(noalias) void MergeFrom(const Message_0000000141246CC0& from);   // 0x0000000141246CC0
};

extern void* g_00000001417E51B0[];   // 0x00000001417E51B0

struct FriendMessage_1411172A0
{
    void** pVtbl;                                          // 0x00
    ::google::protobuf::UnknownFieldSet tUnknown;           // 0x08
    unsigned int nHasBits;                                  // 0x10
    int nCachedSize;                                        // 0x14
    unsigned long long nField1;                             // 0x18
    Array_140724520 tField2;                                // 0x20

    FriendMessage_1411172A0() : pVtbl(g_00000001417E51B0) { SharedCtor(); }
    FriendMessage_1411172A0(const FriendMessage_1411172A0& from) : pVtbl(g_00000001417E51B0)
    {
        SharedCtor();
        ((Message_0000000141246CC0*)this)->MergeFrom((const Message_0000000141246CC0&)from);
    }
    ~FriendMessage_1411172A0() { pVtbl = g_00000001417E51B0; }
    void SharedCtor()
    {
        nCachedSize = 0;
        nField1 = 0;
        nHasBits = 0;
    }
};

struct Lambda_1411172A0
{
    void* pOwner;                           // 0x00
    FriendMessage_1411172A0 tMessage;      // 0x08

    Lambda_1411172A0(void* p, const FriendMessage_1411172A0& m) : pOwner(p), tMessage(m) {}
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(void* pWhere) const = 0;
    virtual FunctionImplBase* MoveTo(void* pWhere) = 0;
    virtual void* GetCallable() = 0;
};

struct FunctionImpl_1411172A0 : FunctionImplBase, Lambda_1411172A0
{
    FunctionImpl_1411172A0(const Lambda_1411172A0& f) : Lambda_1411172A0(f) {}
    void* Destroy(unsigned int nFlags) override;
    void Invoke() override;                                  // 0x000000014111ACF0
    void GetTypeInfo() override;                             // 0x000000014016FC70
    FunctionImplBase* CopyTo(void* pWhere) const override;   // 0x000000014111AC80
    FunctionImplBase* MoveTo(void* pWhere) override;         // 0x000000014111AC80
    void* GetCallable() override;                            // 0x000000014005F300
};

// non-original: the Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
    friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
    friend void* FunctionImpl_1411172A0::Destroy(unsigned int nFlags);   // 0x000000014111E4E0
};

struct Target_Callback { virtual void Destroy(int); };
struct Callback : Storage_1400781C0
{
    Callback(const Callback& source) { aWords[0] = 1; sub_00000001400781C0(this, const_cast<Callback*>(&source)); }
    __forceinline Callback(Lambda_1411172A0 f)
    {
        aWords[0] = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, 0x48, 0x10);
        if (pMemory != this)
            aWords[0] = (unsigned long long)pMemory | 1;
        new (pMemory) FunctionImpl_1411172A0(f);
    }
    ~Callback()
    {
        auto target = (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_Callback*>(aWords[0] & ~1ull) : reinterpret_cast<Target_Callback*>(this);
        if (target)
        {
            target->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Array_134D420 { Callback* data; unsigned long long size, capacity : 63, notOwned : 1;
    void PushBack(const Callback& v)
    {
        if (size == capacity)
            sub_0000000140C2D740(reinterpret_cast<Array_C2D740*>(this), capacity + 1);
        new (data + size) Callback(v);
        ++size;
    }
};
struct Lock_1411172A0
{
    _RTL_SRWLOCK* p;
    Lock_1411172A0(_RTL_SRWLOCK* q) : p(q) { AcquireSRWLockExclusive(p); }
    ~Lock_1411172A0() { ReleaseSRWLockExclusive(p); }
};
struct Owner_1411172A0
{
    char prefix[0x3B8];
    _RTL_SRWLOCK lock;                      // 0x3B8
    Array_134D420 array;                    // 0x3C0
    void sub_00000001411172A0(void* pUnused, const FriendMessage_1411172A0& tMessage);
    __forceinline void Post(const Callback& v)
    {
        AcquireSRWLockExclusive(&lock);
        array.PushBack(v);
        ReleaseSRWLockExclusive(&lock);
    }
};

// Queues a callback that holds the owner and a copy of the message.
// 0x00000001411172A0
void Owner_1411172A0::sub_00000001411172A0(void* pUnused, const FriendMessage_1411172A0& tMessage)
{
    Callback tCallback(Lambda_1411172A0(this, tMessage));
    Post(tCallback);
}
