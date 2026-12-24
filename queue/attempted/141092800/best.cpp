// 0x0000000141092800  registers a friends listener callback: binds the owner and a message copy, queues it under the lock
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"

namespace google {
namespace protobuf {
class UnknownFieldSet
{
public:
    inline UnknownFieldSet() : fields_(NULL) {}
    __declspec(noalias) ~UnknownFieldSet();   // 0x0000000140A02FE0

private:
    void* fields_;
};
}  // namespace protobuf
}  // namespace google

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0*);   // 0x000000014005EF70
struct Storage_14006E5A0 { unsigned long long aWords[5]; };
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0*, Storage_14006E5A0*);   // 0x000000014006E5A0
struct Array_C2D740;
void sub_0000000140BB2850(Array_C2D740*, unsigned long long);   // 0x0000000140BB2850
struct Array_1406B4820;
__declspec(noalias) void sub_00000001406B4820(Array_1406B4820*);   // 0x00000001406B4820


struct Array_1406B4820
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nCapacity;                          // 0x10

    Array_1406B4820() : ppData(nullptr), nSize(0), nCount(0), nCapacity(0) {}
    ~Array_1406B4820() { sub_00000001406B4820(this); }
};

// The typed MergeFrom, under the name its own unit gives the message.
struct Message_00000001411C3D20
{
    // noalias (here and on the two destructors' callees) is non-original: the link saw that none of them keeps its argument.
    __declspec(noalias) void MergeFrom(const Message_00000001411C3D20& from);   // 0x00000001411C3D20
};

extern void* g_00000001416F7878[];   // 0x00000001416F7878

struct FriendMessage_141092800
{
    void** pVtbl;                                          // 0x00
    ::google::protobuf::UnknownFieldSet tUnknown;           // 0x08
    unsigned int nHasBits;                                  // 0x10
    int nCachedSize;                                        // 0x14
    unsigned long long nField1;                             // 0x18
    Array_1406B4820 tField2;                                // 0x20

    FriendMessage_141092800() : pVtbl(g_00000001416F7878) { SharedCtor(); }
    FriendMessage_141092800(const FriendMessage_141092800& from) : pVtbl(g_00000001416F7878)
    {
        SharedCtor();
        ((Message_00000001411C3D20*)this)->MergeFrom((const Message_00000001411C3D20&)from);
    }
    ~FriendMessage_141092800() { pVtbl = g_00000001416F7878; }
    void SharedCtor()
    {
        nCachedSize = 0;
        nField1 = 0;
        nHasBits = 0;
    }
};

struct Lambda_141092800
{
    void* pOwner;                           // 0x00
    FriendMessage_141092800 tMessage;      // 0x08

    Lambda_141092800(void* p, const FriendMessage_141092800& m) : pOwner(p), tMessage(m) {}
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

struct FunctionImpl_141092800 : FunctionImplBase, Lambda_141092800
{
    FunctionImpl_141092800(const Lambda_141092800& f) : Lambda_141092800(f) {}
    void* Destroy(unsigned int nFlags) override;
    void Invoke() override;                                  // 0x00000001410969D0
    void GetTypeInfo() override;                             // 0x0000000140141730
    FunctionImplBase* CopyTo(void* pWhere) const override;   // 0x0000000141096960
    FunctionImplBase* MoveTo(void* pWhere) override;         // 0x0000000141096960
    void* GetCallable() override;                            // 0x000000014005F0E0
};

// non-original: the Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
    friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
    friend void* FunctionImpl_141092800::Destroy(unsigned int nFlags);   // 0x0000000141099D30
};

struct Target_Callback { virtual void Destroy(int); };
struct Callback : Storage_14006E5A0
{
    Callback(const Callback& source) { aWords[0] = 1; sub_000000014006E5A0(this, const_cast<Callback*>(&source)); }
    __forceinline Callback(Lambda_141092800 f)
    {
        aWords[0] = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, 0x48, 0x10);
        if (pMemory != this)
            aWords[0] = (unsigned long long)pMemory | 1;
        new (pMemory) FunctionImpl_141092800(f);
    }
    ~Callback()
    {
        auto target = (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_Callback*>(aWords[0] & ~1ull) : reinterpret_cast<Target_Callback*>(this);
        if (target)
        {
            target->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Array_134D420 { Callback* data; unsigned long long size, capacity : 63, notOwned : 1;
    void PushBack(const Callback& v)
    {
        if (size == capacity)
            sub_0000000140BB2850(reinterpret_cast<Array_C2D740*>(this), capacity + 1);
        new (data + size) Callback(v);
        ++size;
    }
};
struct Lock_141092800
{
    _RTL_SRWLOCK* p;
    Lock_141092800(_RTL_SRWLOCK* q) : p(q) { AcquireSRWLockExclusive(p); }
    ~Lock_141092800() { ReleaseSRWLockExclusive(p); }
};
struct Owner_141092800
{
    char prefix[0x3B8];
    _RTL_SRWLOCK lock;                      // 0x3B8
    Array_134D420 array;                    // 0x3C0
    void sub_0000000141092800(void* pUnused, const FriendMessage_141092800& tMessage);
    __forceinline void Post(const Callback& v)
    {
        AcquireSRWLockExclusive(&lock);
        array.PushBack(v);
        ReleaseSRWLockExclusive(&lock);
    }
};

// Queues a callback that holds the owner and a copy of the message.
// 0x0000000141092800
void Owner_141092800::sub_0000000141092800(void* pUnused, const FriendMessage_141092800& tMessage)
{
    Callback tCallback(Lambda_141092800(this, tMessage));
    Post(tCallback);
}
