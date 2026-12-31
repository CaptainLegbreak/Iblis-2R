// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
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
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_14047DF50;
void sub_000000014047DF50(Array_14047DF50* pArray);   // 0x000000014047DF50
struct Object_1405341C0;
void sub_00000001405341C0(Object_1405341C0* self);   // 0x00000001405341C0
struct Record_140548680 { char aData[0xC0]; };
void sub_0000000140548680(Record_140548680* pBegin, Record_140548680* pEnd);   // 0x0000000140548680
struct Array_140534850;
Array_140534850* sub_0000000140533F00(Array_140534850* pThis, Array_140534850* pOther);   // 0x0000000140533F00

// A text with room for nRoom characters inside it.
template <int nRoom> struct Text_14059B0B0
{
    char* pData;                            // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[nRoom];                    // 0x18

    Text_14059B0B0() { pData = aBuffer; aBuffer[0] = 0; nCapacity = nRoom - 1; bLocal = 1; }
};
struct List_14059B0B0
{
    void* pData = nullptr;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    List_14059B0B0() { nCapacity = 0; bLocal = 0; }
};
// Names and what they stand for.
class Object_14059B0B0
{
    List_14059B0B0 tItems;                  // 0x00
    Text_14059B0B0<0x9B> tPath;             // 0x18
    Text_14059B0B0<0x30> tName;             // 0xD0
    void* pOwned = nullptr;                 // 0x118

public:
    Object_14059B0B0() = default;
    Object_14059B0B0(Object_14059B0B0&&);
    Object_14059B0B0& operator=(Object_14059B0B0&&);
    ~Object_14059B0B0() { sub_00000001405341C0(reinterpret_cast<Object_1405341C0*>(this)); }
};
struct Entry_14059B0B0
{
    Object_14059B0B0 tObject;               // 0x000
    bool bFlag = false;                     // 0x120
};
struct First_14059B0B0 : List_14059B0B0
{
    First_14059B0B0() = default;
    First_14059B0B0(First_14059B0B0&&);
    First_14059B0B0& operator=(First_14059B0B0&&);
    ~First_14059B0B0() { sub_000000014047DF50(reinterpret_cast<Array_14047DF50*>(this)); }
};
// An array with room for four elements inside it.
struct Last_14059B0B0
{
    Record_140548680* pData;                // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    alignas(16) char aBuffer[4 * 0xC0];     // 0x20

    Last_14059B0B0() { pData = reinterpret_cast<Record_140548680*>(aBuffer); nCapacity = 4; bLocal = 1; }
    Last_14059B0B0(Last_14059B0B0&&);
    Last_14059B0B0& operator=(Last_14059B0B0&&);
    ~Last_14059B0B0()
    {
        sub_0000000140548680(pData, pData + nSize);
        if (!bLocal)
        {
            Record_140548680* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};
struct Component_14059B0B0
{
    First_14059B0B0 tFirst;                 // 0x000
    Entry_14059B0B0 tA;                     // 0x018
    Entry_14059B0B0 tB;                     // 0x140
    Entry_14059B0B0 tC;                     // 0x268
    Last_14059B0B0 tLast;                   // 0x390
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14059B0B0>
{
public:
    typedef Component_14059B0B0 value_type;
    allocator() {}
    Component_14059B0B0* allocate(size_t n) { return static_cast<Component_14059B0B0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14059B0B0), alignof(Component_14059B0B0))); }
    void deallocate(Component_14059B0B0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_14059B0B0>>::construct<Component_14059B0B0, Component_14059B0B0>(std::allocator<Component_14059B0B0>&, Component_14059B0B0* const pWhere, Component_14059B0B0&& tValue)
{
    sub_0000000140533F00(reinterpret_cast<Array_140534850*>(pWhere), reinterpret_cast<Array_140534850*>(&tValue));
}
template<> template<> Component_14059B0B0* std::vector<Component_14059B0B0>::_Emplace_reallocate<Component_14059B0B0>(Component_14059B0B0* const pWhere, Component_14059B0B0&& tValue);   // 0x000000014059C5A0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// 0x000000014059B0B0
template Component_14059B0B0& entt::basic_storage<entt::entity, Component_14059B0B0>::emplace<>(const entt::entity nEntity);
