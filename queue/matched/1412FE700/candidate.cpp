// iblis: std:c++17
#include <atomic>
#include <new>
#include <utility>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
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

// The callable a callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_1412FE700
{
    virtual void Destroy(int bFree);
    virtual void Invoke(const bool& bDone);
};

// What is told when nobody wants to know.
struct Ignore_1412FE700 {};
extern void* g_000000014162D4B0[];   // 0x000000014162D4B0

// A type-erased callback: 0x28 bytes of storage, copied by 0x14006E5A0 and moved by 0x14007FF80.
struct Callback_1412FE700 : Storage_14006E5A0
{
    Callback_1412FE700(const Callback_1412FE700& tSource)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(this, const_cast<Callback_1412FE700*>(&tSource));
    }
    Callback_1412FE700(Callback_1412FE700&& tSource)
    {
        aWords[0] = 1;
        sub_000000014007FF80(aWords, tSource.aWords);
    }
    ~Callback_1412FE700()
    {
        Reset();
    }
    void Reset()
    {
        Target_1412FE700* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_1412FE700*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412FE700*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_1412FE700& MoveAssign(Callback_1412FE700&& tSource)
    {
        Reset();
        sub_000000014007FF80(aWords, tSource.aWords);
        return *this;
    }
    Callback_1412FE700()
    {
    }
    __forceinline Target_1412FE700* Get() const
    {
        return (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_1412FE700*>(aWords[0] & ~1ull)
            : (Target_1412FE700*)this;
    }
    __forceinline void operator()(const bool& bDone) const { Get()->Invoke(bDone); }
    __forceinline Callback_1412FE700(const Ignore_1412FE700& tFunctor) { *reinterpret_cast<const void**>(aWords) = g_000000014162D4B0; }
    __forceinline void Swap(Callback_1412FE700& tOther)
    {
        Callback_1412FE700 tTemp(std::move(tOther));
        tOther.MoveAssign(std::move(*this));
        MoveAssign(std::move(tTemp));
    }
};

struct Slot_1412FEC40;
struct Object_1412FE5A0
{
    char a00[0x40];
    int nState;                             // 0x40
    int nLastState;                         // 0x44

    void sub_00000001412FE5A0(void* pArg);   // 0x00000001412FE5A0
    void sub_00000001412FE920(Slot_1412FEC40* pCallback);   // 0x00000001412FE920
    void Start(Callback_1412FE700 tDone);
};

// Starts, unless it runs already; tDone is told how it went.
// 0x00000001412FE700
void Object_1412FE5A0::Start(Callback_1412FE700 tDone)
{
    if (!tDone.Get())
    {
        Callback_1412FE700 tIgnore = Ignore_1412FE700();
        tDone.Swap(tIgnore);
    }
    if (nState != -1)
    {
        tDone(false);
        return;
    }
    nLastState = -1;
    sub_00000001412FE5A0((void*)&(const Text_141311330&)Text_141311330("Starting", 8));
    sub_00000001412FE920((Slot_1412FEC40*)&tDone);
}
