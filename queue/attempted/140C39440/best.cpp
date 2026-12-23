#include "D2R/Allocator.h"

// The game's own new: it can give null, so the constructor is skipped then.
struct GameNew {};
inline void* operator new(size_t nSize, const GameNew&) noexcept { return GetAllocator()->Allocate(nSize, 16); }
inline void operator delete(void*, const GameNew&) noexcept {}

struct CriticalSection_140C39440 { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CriticalSection_140C39440* pLock);

struct Lock_140C39440
{
    CriticalSection_140C39440 tSection;
    Lock_140C39440() { InitializeCriticalSection(&tSection); }
};
struct Map_140C39440
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    Map_140C39440() : nBuckets(8) { nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Maps_140C39440
{
    Map_140C39440 tFirst;                   // 0x00
    Map_140C39440 tSecond;                  // 0x20
};
struct Table_140C39440
{
    Lock_140C39440 tLock;                   // 0x00
    int nState = 0;                         // 0x28
    Map_140C39440 tMap;                     // 0x30
};
struct Slot_140C39440
{
    unsigned long long nValue;              // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* p20 = nullptr;                    // 0x20
    Slot_140C39440() { nValue = 1; }
};
struct Source_141125650;
struct Vector_1410F4210
{
    void* pFirst = nullptr;
    void* pLast = nullptr;
    void* pEnd = nullptr;
};
struct Session_141125650   // vtable 0x00000001417BFE40
{
    Source_141125650* pOwner;               // 0x08
    Vector_1410F4210 tRemovers;             // 0x10

    Session_141125650(Source_141125650* p) : pOwner(p) { Subscribe(); }
    virtual void* Destroy(int nFlags);   // 0x00000001410E86A0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3();   // 0x000000014005F410
    virtual void Slot4();   // 0x000000014005F410
    virtual void Slot5();   // 0x000000014005F410
    void Subscribe();   // 0x0000000141125650
};
struct Session_140C39440 : Session_141125650   // vtable 0x00000001417BD570
{
    Maps_140C39440* pMaps;                  // 0x28
    Table_140C39440 tFirst;                 // 0x30
    Table_140C39440 tSecond;                // 0x80
    Lock_140C39440 tLock;                   // 0xD0
    Slot_140C39440 tFirstSlot;              // 0xF8
    Slot_140C39440 tSecondSlot;             // 0x120

    Session_140C39440(Source_141125650* p) : Session_141125650(p), pMaps(new (GameNew{}) Maps_140C39440()) {}
    void* Destroy(int nFlags) override;   // 0x00000001410EB0C0
    void Slot1() override;   // 0x000000014005F410
    void Slot2() override;   // 0x00000001410EBC60
    void Slot3() override;   // 0x000000014005F410
    void Slot4() override;   // 0x00000001410EB8F0
    void Slot5() override;   // 0x000000014005F410
};
struct Pointer_140C39440
{
    Session_140C39440* p;
    explicit Pointer_140C39440(Session_140C39440* pObject) : p(pObject) {}
};

// Makes a session for its owner.
// 0x0000000140C39440
Pointer_140C39440 sub_0000000140C39440(Source_141125650* pOwner)
{
    return Pointer_140C39440(new (GameNew{}) Session_140C39440(pOwner));
}
