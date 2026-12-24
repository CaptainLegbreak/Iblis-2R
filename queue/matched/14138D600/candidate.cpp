// iblis: std:c++17
#include <atomic>
#include <new>
#include <utility>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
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

// The callable a callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_14138D600
{
    virtual void Destroy(int bFree);
    virtual void Invoke(const bool& bDone);
};

// What is told when nobody wants to know.
struct Ignore_14138D600 {};
extern void* g_00000001417193F0[];   // 0x00000001417193F0

// A type-erased callback: 0x28 bytes of storage, copied by 0x1400781C0 and moved by 0x14008F8C0.
struct Callback_14138D600 : Storage_1400781C0
{
    Callback_14138D600(const Callback_14138D600& tSource)
    {
        aWords[0] = 1;
        sub_00000001400781C0(this, const_cast<Callback_14138D600*>(&tSource));
    }
    Callback_14138D600(Callback_14138D600&& tSource)
    {
        aWords[0] = 1;
        sub_000000014008F8C0(aWords, tSource.aWords);
    }
    ~Callback_14138D600()
    {
        Reset();
    }
    void Reset()
    {
        Target_14138D600* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_14138D600*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_14138D600*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_14138D600& MoveAssign(Callback_14138D600&& tSource)
    {
        Reset();
        sub_000000014008F8C0(aWords, tSource.aWords);
        return *this;
    }
    Callback_14138D600()
    {
    }
    __forceinline Target_14138D600* Get() const
    {
        return (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_14138D600*>(aWords[0] & ~1ull)
            : (Target_14138D600*)this;
    }
    __forceinline void operator()(const bool& bDone) const { Get()->Invoke(bDone); }
    __forceinline Callback_14138D600(const Ignore_14138D600& tFunctor) { *reinterpret_cast<const void**>(aWords) = g_00000001417193F0; }
    __forceinline void Swap(Callback_14138D600& tOther)
    {
        Callback_14138D600 tTemp(std::move(tOther));
        tOther.MoveAssign(std::move(*this));
        MoveAssign(std::move(tTemp));
    }
};

struct Slot_14138DB40;
struct Object_14138D4A0
{
    char a00[0x40];
    int nState;                             // 0x40
    int nLastState;                         // 0x44

    void sub_000000014138D4A0(void* pArg);   // 0x000000014138D4A0
    void sub_000000014138D820(Slot_14138DB40* pCallback);   // 0x000000014138D820
    void Start(Callback_14138D600 tDone);
};

// Starts, unless it runs already; tDone is told how it went.
// 0x000000014138D600
void Object_14138D4A0::Start(Callback_14138D600 tDone)
{
    if (!tDone.Get())
    {
        Callback_14138D600 tIgnore = Ignore_14138D600();
        tDone.Swap(tIgnore);
    }
    if (nState != -1)
    {
        tDone(false);
        return;
    }
    nLastState = -1;
    sub_000000014138D4A0((void*)&(const Text_1413A0190&)Text_1413A0190("Starting", 8));
    sub_000000014138D820((Slot_14138DB40*)&tDone);
}
