// EnTT 3.6 (MIT): adds a component with its default values to an entity and tells the listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <xmmintrin.h>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

typedef __m128 Vec4_140620B40;
struct Owner;
void sub_000000014057CEA0(Owner*);   // 0x000000014057CEA0
struct Object_000000014057CDD0;
Object_000000014057CDD0* sub_000000014057CDD0(Object_000000014057CDD0* pThis, Object_000000014057CDD0* pOther);   // 0x000000014057CDD0

extern const Vec4_140620B40 g_0000000141656AB0;   // 0x0000000141656AB0
extern const Vec4_140620B40 g_0000000141658AE0;   // 0x0000000141658AE0
struct Record_14063C140
{
    bool bFlag = false;                     // 0x00
    Vec4_140620B40 v10 = { 0.0f, -10.0f, 0.0f, 0.0f };   // 0x10
    Vec4_140620B40 v20 = g_0000000141658AE0;             // 0x20
    Vec4_140620B40 v30 = g_0000000141656AB0;     // 0x30
    short n40 = -1;                         // 0x40
    int n44 = 2;                            // 0x44
    int n48 = 0;                            // 0x48
    float n4C = 0.0f;                            // 0x4C
    float f50 = 1.0f;                       // 0x50
    float f54 = 0.9f;                       // 0x54
    float f58 = 0.1f;                       // 0x58
    int n5C = 1;                            // 0x5C
    Vec4_140620B40 v60 = { 0.25f, 1.0f, 1.0f, 0.0f };    // 0x60
    Vec4_140620B40 v70 = { 0.0f, 1.0f, 0.0f, 0.0f };     // 0x70
    Vec4_140620B40 v80 = { 0.0f, 0.0f, 0.1f, 0.0f };     // 0x80
    Vec4_140620B40 v90 = { 0.0f, 0.7f, 0.0f, 1.0f };     // 0x90
    float fA0 = 1.0f / 60.0f;               // 0xA0
    bool bA4 = true;                        // 0xA4
    bool bA5 = false;                       // 0xA5
    float nA8 = 0.0f;                            // 0xA8
    void* pB0 = nullptr;                    // 0xB0
    void* pB8 = nullptr;                    // 0xB8
    void* pC0 = nullptr;                    // 0xC0
    void* pC8 = nullptr;                    // 0xC8

    Record_14063C140& operator=(Record_14063C140&&);
    ~Record_14063C140() { sub_000000014057CEA0(reinterpret_cast<Owner*>(this)); }
};
// The move constructor is a function of its own.
template<> template<> __forceinline decltype(auto) std::vector<Record_14063C140>::_Emplace_back_with_unused_capacity<Record_14063C140>(Record_14063C140&& tValue)
{
    sub_000000014057CDD0(reinterpret_cast<Object_000000014057CDD0*>(_Mypair._Myval2._Mylast), reinterpret_cast<Object_000000014057CDD0*>(&tValue));
    Record_14063C140& tResult = *_Mypair._Myval2._Mylast;
    ++_Mypair._Myval2._Mylast;
    return (tResult);
}

template<> template<> __declspec(noalias) Record_14063C140* std::vector<Record_14063C140>::_Emplace_reallocate<Record_14063C140>(Record_14063C140* const pWhere, Record_14063C140&& tValue);   // 0x000000014063C140
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out (sigh_storage_mixin over basic_storage): the sparse set, the components, and who is told
// about new ones.
struct Storage_140620B40 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Record_14063C140> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Record_14063C140& Emplace(entt::registry& tRegistry, const entt::entity nEntity);
};

struct Span_140620B40
{
    Record_14063C140* pBegin;
    Record_14063C140* pEnd;
    Record_14063C140* pCapacity;
};

// 0x0000000140620B40
Record_14063C140& Storage_140620B40::Emplace(entt::registry& tRegistry, const entt::entity nEntity)
{
    {
        Span_140620B40& tSpan = reinterpret_cast<Span_140620B40&>(tInstances);
        Record_14063C140* const pWhere = tSpan.pEnd;
        Record_14063C140 tNew{};
        if (pWhere == tSpan.pCapacity)
            tInstances._Emplace_reallocate(pWhere, std::move(tNew));
        else
        {
            sub_000000014057CDD0(reinterpret_cast<Object_000000014057CDD0*>(pWhere), reinterpret_cast<Object_000000014057CDD0*>(&tNew));
            ++tSpan.pEnd;
        }
    }
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
