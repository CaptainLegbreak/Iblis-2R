#include "D2R/Allocator.h"

// The game's own new: it can give null, so the constructor is skipped then.
struct GameNew {};
inline void* operator new(size_t nSize, const GameNew&) noexcept { return GetAllocator()->Allocate(nSize, 16); }
inline void operator delete(void*, const GameNew&) noexcept {}

struct CriticalSection_140BBE410 { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CriticalSection_140BBE410* pLock);

struct Lock_140BBE410
{
    CriticalSection_140BBE410 tSection;
    Lock_140BBE410() { InitializeCriticalSection(&tSection); }
};
struct Map_140BBE410
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    Map_140BBE410() : nBuckets(8) { nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Maps_140BBE410
{
    Map_140BBE410 tFirst;                   // 0x00
    Map_140BBE410 tSecond;                  // 0x20
};
struct Table_140BBE410
{
    Lock_140BBE410 tLock;                   // 0x00
    int nState = 0;                         // 0x28
    Map_140BBE410 tMap;                     // 0x30
};
struct Slot_140BBE410
{
    unsigned long long nValue;              // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* p20 = nullptr;                    // 0x20
    Slot_140BBE410() { nValue = 1; }
};
struct Source_1410A0F20;
struct Vector_14106FF30
{
    void* pFirst = nullptr;
    void* pLast = nullptr;
    void* pEnd = nullptr;
};
struct Session_1410A0F20   // vtable 0x00000001416D2860
{
    Source_1410A0F20* pOwner;               // 0x08
    Vector_14106FF30 tRemovers;             // 0x10

    Session_1410A0F20(Source_1410A0F20* p) : pOwner(p) { Subscribe(); }
    virtual void* Destroy(int nFlags);   // 0x00000001410643D0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3();   // 0x0000000140063C80
    virtual void Slot4();   // 0x0000000140063C80
    virtual void Slot5();   // 0x0000000140063C80
    void Subscribe();   // 0x00000001410A0F20
};
struct Session_140BBE410 : Session_1410A0F20   // vtable 0x00000001416CFF90
{
    Maps_140BBE410* pMaps;                  // 0x28
    Table_140BBE410 tFirst;                 // 0x30
    Table_140BBE410 tSecond;                // 0x80
    Lock_140BBE410 tLock;                   // 0xD0
    Slot_140BBE410 tFirstSlot;              // 0xF8
    Slot_140BBE410 tSecondSlot;             // 0x120

    Session_140BBE410(Source_1410A0F20* p) : Session_1410A0F20(p), pMaps(new (GameNew{}) Maps_140BBE410()) {}
    void* Destroy(int nFlags) override;   // 0x0000000141066DF0
    void Slot1() override;   // 0x0000000140063C80
    void Slot2() override;   // 0x0000000141067990
    void Slot3() override;   // 0x0000000140063C80
    void Slot4() override;   // 0x0000000141067620
    void Slot5() override;   // 0x0000000140063C80
};
struct Pointer_140BBE410
{
    Session_140BBE410* p;
    explicit Pointer_140BBE410(Session_140BBE410* pObject) : p(pObject) {}
};

// Makes a session for its owner.
// 0x0000000140BBE410
Pointer_140BBE410 sub_0000000140BBE410(Source_1410A0F20* pOwner)
{
    return Pointer_140BBE410(new (GameNew{}) Session_140BBE410(pOwner));
}
