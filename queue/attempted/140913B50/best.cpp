// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <cstdint>
#include <vector>
#include <cmath>
#include <optional>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Vector3_140913B50 { float x, y, z; };
struct Camera_140913B50
{
    char pad00[0x10C];
    std::optional<Vector3_140913B50> tPlace;   // 0x10C
    char pad11C[0x130 - 0x11C];
    float fExposure;                        // 0x130
    float fLuminance;                       // 0x134
};
struct Component_140913B50
{
    Camera_140913B50* pCamera;               // 0x00
};

unsigned int sub_00000001405B9D50();   // 0x00000001405B9D50

struct Pool_140913B50
{
    void* pUnk00;
    unsigned int** pPages;                  // 0x08
    unsigned int** pPagesEnd;               // 0x10

    __forceinline bool Has(unsigned int nEntity) const
    {
        const unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(pPagesEnd - pPages) && pPages[nPage] && (pPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};
struct Slot_140913B50
{
    char pad00[0x20];
    Pool_140913B50* pPool;                   // 0x20
};
struct Registry_140913B50
{
    Slot_140913B50* pBegin;                  // 0x00
    Slot_140913B50* pEnd;                    // 0x08

    struct View { const Pool_140913B50* pPool; __forceinline bool Contains(unsigned int nEntity) const { return pPool && pPool->Has(nEntity); } };
    __forceinline View Get() const
    {
        const unsigned int nType = sub_00000001405B9D50();
        View t;
        t.pPool = nType < (unsigned long long)(pEnd - pBegin) ? pBegin[nType].pPool : nullptr;
        return t;
    }
    __forceinline bool Has(unsigned int nEntity) const
    {
        const View t = Get();
        const View& r = t;
        return r.Contains(nEntity);
    }
};

// Sets the camera's exposure, and notes where the main one stands.
struct Visit_140913B50
{
    const float* pExposure;                 // 0x00
    Registry_140913B50** ppRegistry;         // 0x08
    std::optional<Vector3_140913B50>* pPlace;  // 0x10

    void operator()(const entt::entity& nEntity, const Component_140913B50& tComponent) const
    {
        Camera_140913B50* const pCamera = tComponent.pCamera;
        if (pCamera)
        {
            const float fExposure = *pExposure;
            pCamera->fExposure = fExposure;
            pCamera->fLuminance = 0.18f / (powf(2.0f, fExposure) * 10.0f / 65.0f);
            if ((*ppRegistry)->Has(reinterpret_cast<const unsigned int&>(nEntity)) && tComponent.pCamera->tPlace)
            {
                const Vector3_140913B50 tHere = *tComponent.pCamera->tPlace;
                *pPlace = tHere;
            }
        }
    }
};

// 0x0000000140913B50
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140913B50>::each<Visit_140913B50>(Visit_140913B50) const;
