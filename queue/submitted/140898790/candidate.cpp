// iblis: std:c++17
// Adds a component with its default values to an EnTT pool for one entity.
#include <intrin.h>
#include <cstdint>
#include <vector>
#include "entt/entt.hpp"

struct Block_140898790
{
    float x, y, z, w;
};
struct Pair_140898790
{
    float x, y;
};
extern const Block_140898790 g_000000014157A420;   // 0x000000014157A420

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

struct Resource_1408AAD30
{
    void Release();   // 0x00000001408AAD30
};
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70

// A string with room for 0x9A characters of its own; the capacity's top bit is set while the text is there.
struct String_140898790
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0xA0];             // 0x18

    __forceinline String_140898790(const char* pText, unsigned long long nLength)
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000009Aull;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline ~String_140898790()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct SharedRef_140898790
{
    void* p = nullptr;

    __forceinline ~SharedRef_140898790()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
};
struct LinkedRef_140898790
{
    Resource_1408AAD30* p = nullptr;

    __forceinline ~LinkedRef_140898790()
    {
        if (p)
            p->Release();
    }
};

struct Object_1405334C0
{
    float f0 = 15.0f;   // 0x0
    float f4 = 0.0f;   // 0x4
    Block_140898790 t8 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x8
    Block_140898790 t18 = g_000000014157A420;   // 0x18
    float f28 = 0.8f;   // 0x28
    float f2C = 0.0f;   // 0x2C
    Block_140898790 t30 = { 0.0f, 1.0f, 0.0f, 0.0f };   // 0x30
    float f40 = 5000.0f;   // 0x40
    float f44 = 5.0f;   // 0x44
    float f48 = 1.0f;   // 0x48
    Pair_140898790 t4C = { 1.0f, 1.0f };   // 0x4C
    Block_140898790 t54 = { 0.25f, 0.25f, 0.75f, 0.75f };   // 0x54
    float f64 = 0.0f;   // 0x64
    float f68 = 0.0f;   // 0x68
    Pair_140898790 t6C = { -1.0f, 0.0f };   // 0x6C
    float f74 = 0.0f;   // 0x74
    float f78 = 0.0f;   // 0x78
    float f7C = 1.0f;   // 0x7C
    float f80 = 1.0f;   // 0x80
    float f84 = 0.0f;   // 0x84
    float f88 = 1.0f;   // 0x88
    Pair_140898790 t8C = { 8.0f, 8.0f };   // 0x8C
    float f94 = 8.0f;   // 0x94
    Pair_140898790 t98 = { 64.0f, 6.0f };   // 0x98
    float fA0 = 64.0f;   // 0xA0
    Pair_140898790 tA4 = { 1.0f, 1.0f };   // 0xA4
    float fAC = 1.0f;   // 0xAC
    Pair_140898790 tB0 = { 0.0f, 0.0f };   // 0xB0
    float fB8 = 0.0f;   // 0xB8
    float fBC = 0.0f;   // 0xBC
    float fC0 = 0.5f;   // 0xC0
    float fC4 = 0.6f;   // 0xC4
    float fC8 = 0.75f;   // 0xC8
    float fCC = 15.0f;   // 0xCC
    float fD0 = 1.0f;   // 0xD0
    float fD4 = 0.3f;   // 0xD4
    float fD8 = 0.05f;   // 0xD8
    float fDC = 0.25f;   // 0xDC
    float fE0 = 0.25f;   // 0xE0
    float fE4 = 0.5f;   // 0xE4
    Pair_140898790 tE8 = { 0.0f, 0.0f };   // 0xE8
    float fF0 = 0.0f;   // 0xF0
    float fF4 = 0.0f;   // 0xF4
    float fF8 = 0.0f;   // 0xF8
    Pair_140898790 tFC = { 0.0f, 0.0f };   // 0xFC
    float f104 = 0.0f;   // 0x104
    float f108 = 0.0f;   // 0x108
    float f10C = 0.0f;   // 0x10C
    String_140898790 tName{ "", 0 };   // 0x110
    SharedRef_140898790 tShared;       // 0x1C8
    float f1D0 = 750.0f;               // 0x1D0
    float f1D4 = 0.5f;                 // 0x1D4
    float f1D8 = 4.0f;                 // 0x1D8
    float f1DC = 1.0f;                 // 0x1DC
    LinkedRef_140898790 tLinked;       // 0x1E0

    __forceinline Object_1405334C0() {}
    Object_1405334C0(Object_1405334C0&& tOther);   // 0x00000001405334C0
};
typedef Object_1405334C0 Component_1408517E0;
template<> template<> Component_1408517E0* std::vector<Component_1408517E0>::_Emplace_reallocate<Component_1408517E0>(Component_1408517E0* const pWhere, Component_1408517E0&& tValue);   // 0x0000000140857F30
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, then the components.
struct Storage_140898790 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1408517E0> tInstances;            // 0x38

    Component_1408517E0* Emplace(const entt::entity nEntity);
};

// 0x0000000140898790
Component_1408517E0* Storage_140898790::Emplace(const entt::entity nEntity)
{
    tInstances.push_back(Component_1408517E0{});
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    return &tInstances.back();
}
