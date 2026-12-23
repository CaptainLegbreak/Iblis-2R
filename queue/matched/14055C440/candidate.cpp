// EnTT 3.6 (MIT): gives an entity its component of materials.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Resource_14094F860
{
    void Release();   // 0x000000014094F860
};
struct Resource_1408F7D90
{
    void Release();   // 0x00000001408F7D90
};
struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0
struct Owner;
void sub_00000001408F8C90(Owner* self);   // 0x00000001408F8C90
template<class T> struct Ref_1408F88A0
{
    T* p;                                   // 0x00

    Ref_1408F88A0() : p(nullptr) {}
    ~Ref_1408F88A0() { if (p) p->Release(); }
};
struct Range_1408F88A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    Range_1408F88A0() : p00(nullptr), p08(nullptr) {}
};
struct Ranges_14055C440
{
    Range_1408F88A0 tFirst;                 // 0x00
    Range_1408F88A0 tSecond;                // 0x10

    ~Ranges_14055C440() { sub_000000014054B4E0((Object_000000014054B4E0*)this); }
};
// A material's state: names' hashes, three counted references and their settings.
struct Material_1408F88A0
{
    Range_1408F88A0 tRange;                 // 0x00
    Ranges_14055C440 tRanges;               // 0x10
    int n30 = -1;                           // 0x30
    unsigned int nHash34 = 0x811C9DC5;      // 0x34: FNV-1a of nothing until set
    unsigned int nHash38 = 0x811C9DC5;      // 0x38
    unsigned int nHash3C = 0x811C9DC5;      // 0x3C
    Ref_1408F88A0<Resource_14094F860> tRef40;   // 0x40
    Ref_1408F88A0<Resource_14094F860> tRef48;   // 0x48
    Ref_1408F88A0<Resource_1408F7D90> tRef50;   // 0x50
    float f58 = 1.0f;                       // 0x58
    float f5C = 0.0f;                       // 0x5C
    unsigned char b60 = 1;                  // 0x60
    unsigned char b61 = 0;                  // 0x61
    unsigned int nHash64 = 0x933B5BDE;      // 0x64
    unsigned char b68 = 0;                  // 0x68
    unsigned char b69 = 1;                  // 0x69

    Material_1408F88A0() {}
    Material_1408F88A0(Material_1408F88A0&& tOther);   // 0x00000001408F88A0
    Material_1408F88A0& operator=(Material_1408F88A0&&);
    ~Material_1408F88A0() { sub_00000001408F8C90((Owner*)this); }
};
struct Array_1401B05F0;
void sub_00000001401B05F0(Array_1401B05F0* pThis, Array_1401B05F0* pOther);   // 0x00000001401B05F0
struct Owner;
void sub_00000001401B1CB0(Owner* pFirst, Owner* pLast);   // 0x00000001401B1CB0
struct Materials_14055C440
{
    Material_1408F88A0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage inside the object)
    char aStorage[4 * sizeof(Material_1408F88A0)];   // 0x18

    Materials_14055C440() { nCount = 0; pData = (Material_1408F88A0*)aStorage; nCapacity = 0x8000000000000004ull; }
    Materials_14055C440(Materials_14055C440&& tOther)
    {
        nCount = 0; pData = (Material_1408F88A0*)aStorage; nCapacity = 0x8000000000000004ull;
        sub_00000001401B05F0((Array_1401B05F0*)this, (Array_1401B05F0*)&tOther);
    }
    Materials_14055C440& operator=(Materials_14055C440&&);
    ~Materials_14055C440()
    {
        sub_00000001401B1CB0((Owner*)pData, (Owner*)(pData + nCount));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Component_14055C440
{
    float f00 = 3.5f;                       // 0x00
    Material_1408F88A0 tMaterial;           // 0x08
    Materials_14055C440 tMaterials;         // 0x78
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14055C440>
{
public:
    typedef Component_14055C440 value_type;
    allocator() {}
    Component_14055C440* allocate(size_t n) { return static_cast<Component_14055C440*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14055C440), alignof(Component_14055C440))); }
    void deallocate(Component_14055C440* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_14055C440* std::vector<Component_14055C440>::_Emplace_reallocate<Component_14055C440>(Component_14055C440* const pWhere, Component_14055C440&& tValue);   // 0x00000001405B6390
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14055C440 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14055C440> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Component_14055C440& Emplace(entt::registry& tRegistry, const entt::entity nEntity);
};

// 0x000000014055C440
Component_14055C440& Storage_14055C440::Emplace(entt::registry& tRegistry, const entt::entity nEntity)
{
    tInstances.push_back(Component_14055C440{});
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
