// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity a component with its default settings.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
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
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// non-original observed bit-preserving member-copy view. Natural alignment gaps are deliberately left untouched; no extra storage is copied.
struct Record_57D790{unsigned char byte00;unsigned f04,f08,f0C,f10,f14,f18,f1C,f20,f24,f28,f2C,f30,f34,f38,f3C,f40,f44,f48,f4C,f50,f54,f58;unsigned long long word60,word68;unsigned char byte70;unsigned f74;unsigned long long word78;unsigned char byte80;unsigned f84,f88,f8C,f90,f94,f98,f9C,fA0,fA4,fA8,fAC,fB0,fB4,fB8,fBC,fC0,fC4,fC8,fCC,fD0,fD4;
};
// 0x000000014057D790
static __declspec(noinline) Record_57D790*sub_000000014057D790(Record_57D790*self,const Record_57D790*other){
self->byte00=other->byte00;
self->f04=other->f04;
self->f08=other->f08;
self->f0C=other->f0C;
self->f10=other->f10;
self->f14=other->f14;
self->f18=other->f18;
self->f1C=other->f1C;
self->f20=other->f20;
self->f24=other->f24;
self->f28=other->f28;
self->f2C=other->f2C;
self->f30=other->f30;
self->f34=other->f34;
self->f38=other->f38;
self->f3C=other->f3C;
self->f40=other->f40;
self->f44=other->f44;
self->f48=other->f48;
self->f4C=other->f4C;
self->f50=other->f50;
self->f54=other->f54;
self->f58=other->f58;
self->word60=other->word60;
self->word68=other->word68;
self->byte70=other->byte70;
self->f74=other->f74;
self->word78=other->word78;
self->byte80=other->byte80;
self->f84=other->f84;
self->f88=other->f88;
self->f8C=other->f8C;
self->f90=other->f90;
self->f94=other->f94;
self->f98=other->f98;
self->f9C=other->f9C;
self->fA0=other->fA0;
self->fA4=other->fA4;
self->fA8=other->fA8;
self->fAC=other->fAC;
self->fB0=other->fB0;
self->fB4=other->fB4;
self->fB8=other->fB8;
self->fBC=other->fBC;
self->fC0=other->fC0;
self->fC4=other->fC4;
self->fC8=other->fC8;
self->fCC=other->fCC;
self->fD0=other->fD0;
self->fD4=other->fD4;
return self;}
// The component's settings with their defaults; what each one means isn't known.
struct Component_1405A4970
{
    bool b00;                 // 0x00
    float f04;              // 0x04
    float f08;              // 0x08
    float f0C;              // 0x0C
    float f10;            // 0x10
    float f14;           // 0x14
    float f18;            // 0x18
    float f1C;           // 0x1C
    float f20;             // 0x20
    float f24;           // 0x24
    float f28;             // 0x28
    float f2C;           // 0x2C
    float f30;             // 0x30
    float f34;              // 0x34
    float f38;             // 0x38
    float f3C;            // 0x3C
    float f40;              // 0x40
    float f44;              // 0x44
    float f48;             // 0x48
    float f4C;              // 0x4C
    float f50;             // 0x50
    float f54;             // 0x54
    float f58;             // 0x58
    void* p60;             // 0x60
    void* p68;             // 0x68
    bool b70;                // 0x70
    float f74;              // 0x74
    void* p78;             // 0x78
    bool b80;                // 0x80
    unsigned int nHash0;   // 0x84
    unsigned int nHash1;   // 0x88
    unsigned int nHash2;   // 0x8C
    unsigned int nHash3;   // 0x90
    unsigned int nHash4;   // 0x94
    unsigned int nHash5;   // 0x98
    unsigned int nHash6;   // 0x9C
    unsigned int nHash7;   // 0xA0
    int nA4;                     // 0xA4
    int nA8;                     // 0xA8
    int nAC;                     // 0xAC
    int nB0;                     // 0xB0
    int nB4;                     // 0xB4
    int nB8;                     // 0xB8
    int nBC;                     // 0xBC
    int nC0;                     // 0xC0
    int nC4;                     // 0xC4
    int nC8;                     // 0xC8
    int nComponent_1405A4970;                     // 0xComponent_1405A4970
    int nD0;                     // 0xD0
    int nD4;                     // 0xD4

    Component_1405A4970()
        : b00(true),
          f04(0.0f),
          f08(0.0f),
          f0C(0.0f),
          f10(180.0f),
          f14(1080.0f),
          f18(180.0f),
          f1C(1080.0f),
          f20(30.0f),
          f24(1080.0f),
          f28(30.0f),
          f2C(1080.0f),
          f30(30.0f),
          f34(0.4f),
          f38(90.0f),
          f3C(120.0f),
          f40(0.1f),
          f44(0.2f),
          f48(0.25f),
          f4C(0.1f),
          f50(30.0f),
          f54(0.25f),
          f58(0.25f),
          p60(nullptr),
          p68(nullptr),
          b70(false),
          f74(0.034f),
          p78(nullptr),
          b80(false),
          nHash0(0x811C9DC5),
          nHash1(0x811C9DC5),
          nHash2(0x811C9DC5),
          nHash3(0x811C9DC5),
          nHash4(0x811C9DC5),
          nHash5(0x811C9DC5),
          nHash6(0x811C9DC5),
          nHash7(0x811C9DC5),
          nA4(-1),
          nA8(-1),
          nAC(-1),
          nB0(-1),
          nB4(-1),
          nB8(-1),
          nBC(-1),
          nC0(-1),
          nC4(-1),
          nC8(-1),
          nComponent_1405A4970(-1),
          nD0(-1),
          nD4(-1)
    {
    }
    __forceinline Component_1405A4970(const Component_1405A4970& tOther) { sub_000000014057D790(reinterpret_cast<Record_57D790*>(this), reinterpret_cast<const Record_57D790*>(&tOther)); }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405A4970>
{
public:
    typedef Component_1405A4970 value_type;
    allocator() {}
    Component_1405A4970* allocate(size_t n) { return static_cast<Component_1405A4970*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1405A4970), alignof(Component_1405A4970))); }
    void deallocate(Component_1405A4970* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_1405A4970* std::vector<Component_1405A4970>::_Umove(Component_1405A4970* pFirst, Component_1405A4970* pLast, Component_1405A4970* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1405A4970>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it
template<> template<> Component_1405A4970* std::vector<Component_1405A4970>::_Emplace_reallocate<Component_1405A4970>(Component_1405A4970* const pWhere, Component_1405A4970&& tValue);   // 0x00000001405C0570
// iblis: differs the standard library's own name for it


// The component's pool, as EnTT lays it out: the sparse set and the components.
struct Storage_1405A4970 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405A4970> tInstances;            // 0x38

    Component_1405A4970& Emplace(const entt::entity nEntity);
};

// 0x00000001405A4970
Component_1405A4970& Storage_1405A4970::Emplace(const entt::entity nEntity)
{
    tInstances.push_back(Component_1405A4970());
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    return tInstances.back();
}
