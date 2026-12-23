// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its placement component.
#include <intrin.h>
#include <cstdint>
#include <cfloat>
#include <vector>
#include <atomic>
#include <xmmintrin.h>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

extern "C" float sinf(float fValue);
extern "C" float cosf(float fValue);
#pragma function(sinf, cosf)

struct RefCount_1406F9C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};
struct Weak_1406F9C50
{
    void* p = nullptr;                      // 0x00
    RefCount_1406F9C50* pRep = nullptr;     // 0x08

    Weak_1406F9C50() {}
    Weak_1406F9C50(const Weak_1406F9C50& t);
    ~Weak_1406F9C50()
    {
        if (pRep && pRep->nWeaks.fetch_sub(1) == 1)
            pRep->DeleteThis();
    }
};
struct Vector3_1406F9C50 { float x, y, z; };
extern const Vector3_1406F9C50 g_00000001416599D0;   // 0x00000001416599D0
struct Quaternion_1406F9C50
{
    float x, y, z, w;
    
};
inline Quaternion_1406F9C50 FromAxisAngle(const Vector3_1406F9C50& v, float fAngle) { const float fHalf = fAngle * 0.5f; const float fSin = sinf(fHalf); return { v.x * fSin, v.y * fSin, v.z * fSin, cosf(fHalf) }; }
struct Component_1406F9C50
{
    bool a00[4] = {};                       // 0x00
    Vector3_1406F9C50 tValue04 = g_00000001416599D0;       // 0x04
    unsigned long long nValue10 = 0; unsigned long long nValue18 = 0;
    bool b20 = false; bool b21 = false; bool b22 = false; bool b23 = false;                       // 0x20
    Quaternion_1406F9C50 tValue24 = FromAxisAngle({ 0.0f, 1.0f, 0.0f }, 0.785398163f);        // 0x24
    unsigned int nHash34 = 0x811C9DC5;      // 0x34: FNV-1a of nothing until set
    bool a38[8] = {}; bool b40 = false; bool b41 = false; bool b42 = false; bool b43 = false;
    Weak_1406F9C50 tObject;                 // 0x48
    int nValue58 = 0;                       // 0x58
};

template<> void std::vector<Component_1406F9C50>::push_back(Component_1406F9C50&& tValue);   // 0x00000001406FC910

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140706BE0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406F9C50> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Component_1406F9C50& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.push_back(Component_1406F9C50{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Pool_140580220;
struct Registry_140580220
{
    Pool_140580220& Assure();   // 0x0000000140580220
};

// 0x0000000140706BE0
Component_1406F9C50& sub_0000000140706BE0(Registry_140580220& tRegistry, const entt::entity nEntity)
{
    return reinterpret_cast<Storage_140706BE0&>(tRegistry.Assure()).Emplace(reinterpret_cast<entt::registry&>(tRegistry), nEntity);
}
