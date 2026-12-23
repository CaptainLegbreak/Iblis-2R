extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390

#include <new>
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};

struct Message_00000001411765B0
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
    int f_1C;                               // 0x1C
    int f_20;                               // 0x20

    __forceinline Message_00000001411765B0(const Message_00000001411765B0& from) : pVtbl(g_00000001417CBF80), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
};

struct Message_000000014119D330
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    // Volatile stands in for the real type: it keeps the vtable store ahead of the call's arguments.
    void* volatile p10;                     // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20

    __forceinline Message_000000014119D330(const Message_000000014119D330& from) : pVtbl((void**)((char*)((const char*)g_00000001417CE390))), internal_metadata(nullptr)
    {
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
};

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890(const String_140035890& o);
};
void sub_000000014005CDA0(String_140035890* pThis, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline String_140035890::String_140035890(const String_140035890& o) { sub_000000014005CDA0(this, o.pData, o.nSize); }

struct Payload_1413832F0
{
    void* aData[5];

    Payload_1413832F0(const Payload_1413832F0& o);   // 0x000000014008D6F0
};

struct Bound_14110D8F0
{
    unsigned long long nId;
    Message_00000001411765B0 tFirst;
    Message_000000014119D330 tSecond;
    String_140035890 tText;
    Payload_1413832F0 tPayload;

    __forceinline Bound_14110D8F0(const Bound_14110D8F0& o) : nId(o.nId), tFirst(o.tFirst), tSecond(o.tSecond), tText(o.tText), tPayload(o.tPayload) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_14110D8F0 : FunctionImplBase
{
    Bound_14110D8F0 tBound;                 // 0x08

    __forceinline Holder_14110D8F0(const Bound_14110D8F0& t) : tBound(t) {}
};

struct Impl_14110D8F0 : Holder_14110D8F0
{
    __forceinline Impl_14110D8F0(const Bound_14110D8F0& t) : Holder_14110D8F0(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141110480
    void Invoke() override;   // 0x000000014110D9B0
    void GetTypeInfo() override;   // 0x00000001408C64B0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110D8E0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F300
};

// Copies the callable into tWhere with its captures.
// 0x000000014110D8F0
FunctionImplBase* Impl_14110D8F0::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_14110D8F0(tBound);
}

