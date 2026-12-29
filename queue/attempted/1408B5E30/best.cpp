// iblis: std:c++17
#include <atomic>
#include <algorithm>
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Load_1408B5E30
{
    char pad00[0xC8];
    std::atomic<unsigned char> nState;      // 0xC8
    int GetState() const { return nState.load(std::memory_order_acquire); }
};
struct Filter_1408A8A20
{
    void* p00;                              // 0x00
    long long nFrame;                       // 0x08
    char pad10[0x10];
    Load_1408B5E30* pLoad;                         // 0x20
    char pad28[0x2F0];
    int nFrames;                            // 0x318

    void Show(long long n);
    int GetFrames() const { Wait(); return nFrames; }
    void Wait() const { while (pLoad->nState.load(std::memory_order_relaxed) != 4) {} }
    bool IsReady() const { return pLoad->GetState() == 4; }
};
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20
inline void Filter_1408A8A20::Show(long long n) { if (nFrame != n) { nFrame = n; sub_00000001408A8A20(this); } }
struct Component_1404EDD10
{
    Filter_1408A8A20* pFilter;              // 0x00
    char a08[0x80];
};
using Pool_1404EDD10 = entt::basic_storage<Entity, Component_1404EDD10>;
struct Registry_1404CC7E0
{
    char pad00[0x30];
    Entity* pFirst;                         // 0x30
    Entity* pLast;                          // 0x38

    bool valid(Entity nEntity) const
    {
        const unsigned int n = static_cast<unsigned int>(nEntity); const unsigned long long nAt = n & 0xFFFFF; return nAt < static_cast<unsigned long long>(pLast - pFirst) && static_cast<unsigned int>(pFirst[nAt]) == n;
    }
    static unsigned long long ToIndex(Entity n) { return static_cast<unsigned int>(n) & 0xFFFFF; }
    Pool_1404EDD10& Assure();   // 0x00000001404CC7E0
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
inline bool IsValid(const Registry_1404CC7E0* p, Entity n) { return p->valid(n); }
struct Track_1408B5E30
{
    char pad00[0x10];
    float fTime;                            // 0x10
    char pad14[4];
    Entity nEntity;                         // 0x18
    bool bReverse;                          // 0x1C
    float fDuration;                        // 0x20
};
inline const float& MinR(const float& a, const float& b) { return b < a ? b : a; }
inline const float& MaxR(const float& a, const float& b) { return a < b ? b : a; }
inline const float& Clamp(const float& f, const float& fLow, const float& fHigh) { return f < fLow ? fLow : MinR(f, fHigh); }
inline float Clamp01(float f) { return Clamp(f, 0.0f, 1.0f); }

// Shows the frame of an animated texture that fits the time passed.
// 0x00000001408B5E30
bool sub_00000001408B5E30(void* pUnused, const Track_1408B5E30* pTrack, unsigned int n2)
{
    Registry_1404CC7E0* pRegistry = static_cast<Registry_1404CC7E0*>(sub_000000014066B4D0());
    if (!pRegistry->valid(pTrack->nEntity)) return false; const Entity nEntity = pTrack->nEntity; if (false)
        return false;
    Component_1404EDD10& t = pRegistry->Assure().get(nEntity);
    Filter_1408A8A20* pFilter = t.pFilter;
    pFilter->Wait();
    const int nFrames = pFilter->nFrames;
    int nFrame = static_cast<int>(nFrames * Clamp01(pTrack->fTime / pTrack->fDuration));
    if (pTrack->bReverse)
        nFrame = nFrames - nFrame - 1;
    Filter_1408A8A20* const pTo = t.pFilter; if (pTo->nFrame != nFrame) { pTo->nFrame = nFrame; sub_00000001408A8A20(pTo); }
    return true;
}
