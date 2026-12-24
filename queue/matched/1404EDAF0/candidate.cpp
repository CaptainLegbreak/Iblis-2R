// EnTT 3.6 (MIT): gives an entity its component of materials.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Resource_1408DDF30
{
    void Release();   // 0x00000001408DDF30
};
struct Resource_1408869A0
{
    void Release();   // 0x00000001408869A0
};
struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80
struct Owner;
void sub_00000001408878A0(Owner* self);   // 0x00000001408878A0
template<class T> struct Ref_1408874B0
{
    T* p;                                   // 0x00

    Ref_1408874B0() : p(nullptr) {}
    ~Ref_1408874B0() { if (p) p->Release(); }
};
struct Range_1408874B0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    Range_1408874B0() : p00(nullptr), p08(nullptr) {}
};
struct Ranges_1404EDAF0
{
    Range_1408874B0 tFirst;                 // 0x00
    Range_1408874B0 tSecond;                // 0x10

    ~Ranges_1404EDAF0() { sub_00000001404DCC80((Object_00000001404DCC80*)this); }
};
// A material's state: names' hashes, three counted references and their settings.
struct Material_1408874B0
{
    Range_1408874B0 tRange;                 // 0x00
    Ranges_1404EDAF0 tRanges;               // 0x10
    int n30 = -1;                           // 0x30
    unsigned int nHash34 = 0x811C9DC5;      // 0x34: FNV-1a of nothing until set
    unsigned int nHash38 = 0x811C9DC5;      // 0x38
    unsigned int nHash3C = 0x811C9DC5;      // 0x3C
    Ref_1408874B0<Resource_1408DDF30> tRef40;   // 0x40
    Ref_1408874B0<Resource_1408DDF30> tRef48;   // 0x48
    Ref_1408874B0<Resource_1408869A0> tRef50;   // 0x50
    float f58 = 1.0f;                       // 0x58
    float f5C = 0.0f;                       // 0x5C
    unsigned char b60 = 1;                  // 0x60
    unsigned char b61 = 0;                  // 0x61
    unsigned int nHash64 = 0x933B5BDE;      // 0x64
    unsigned char b68 = 0;                  // 0x68
    unsigned char b69 = 1;                  // 0x69

    Material_1408874B0() {}
    Material_1408874B0(Material_1408874B0&& tOther);   // 0x00000001408874B0
    Material_1408874B0& operator=(Material_1408874B0&&);
    ~Material_1408874B0() { sub_00000001408878A0((Owner*)this); }
};
struct Array_140172CA0;
void sub_0000000140172CA0(Array_140172CA0* pThis, Array_140172CA0* pOther);   // 0x0000000140172CA0
struct Owner;
void sub_0000000140174360(Owner* pFirst, Owner* pLast);   // 0x0000000140174360
struct Materials_1404EDAF0
{
    Material_1408874B0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage inside the object)
    char aStorage[4 * sizeof(Material_1408874B0)];   // 0x18

    Materials_1404EDAF0() { nCount = 0; pData = (Material_1408874B0*)aStorage; nCapacity = 0x8000000000000004ull; }
    Materials_1404EDAF0(Materials_1404EDAF0&& tOther)
    {
        nCount = 0; pData = (Material_1408874B0*)aStorage; nCapacity = 0x8000000000000004ull;
        sub_0000000140172CA0((Array_140172CA0*)this, (Array_140172CA0*)&tOther);
    }
    Materials_1404EDAF0& operator=(Materials_1404EDAF0&&);
    ~Materials_1404EDAF0()
    {
        sub_0000000140174360((Owner*)pData, (Owner*)(pData + nCount));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Component_1404EDAF0
{
    float f00 = 3.5f;                       // 0x00
    Material_1408874B0 tMaterial;           // 0x08
    Materials_1404EDAF0 tMaterials;         // 0x78
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1404EDAF0>
{
public:
    typedef Component_1404EDAF0 value_type;
    allocator() {}
    Component_1404EDAF0* allocate(size_t n) { return static_cast<Component_1404EDAF0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1404EDAF0), alignof(Component_1404EDAF0))); }
    void deallocate(Component_1404EDAF0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1404EDAF0* std::vector<Component_1404EDAF0>::_Emplace_reallocate<Component_1404EDAF0>(Component_1404EDAF0* const pWhere, Component_1404EDAF0&& tValue);   // 0x00000001405478C0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1404EDAF0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1404EDAF0> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Component_1404EDAF0& Emplace(entt::registry& tRegistry, const entt::entity nEntity);
};

// 0x00000001404EDAF0
Component_1404EDAF0& Storage_1404EDAF0::Emplace(entt::registry& tRegistry, const entt::entity nEntity)
{
    tInstances.push_back(Component_1404EDAF0{});
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
