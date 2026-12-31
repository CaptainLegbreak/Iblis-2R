// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
enum class LoadState_1408B5E30 : unsigned char { Ready = 4 };
// What a texture is loaded from: the resource 0x1408A7E50 puts at +0x20 and counts uses of at +0xC4.
struct Load_1408B5E30
{
    char pad00[0xC8];
    // Atomic: the worker 0x14089C500 changes this byte with locked instructions, `lock cmpxchg` at 0x14089C51A and `xchg` at
    // 0x14089C598, and gives the same resource back with 0x14089C0D0. std::atomic's load() puts the value in al, not cl.
    volatile LoadState_1408B5E30 nState;    // 0xC8
};
struct Filter_1408A8A20
{
    void* p00;                              // 0x00
    long long nOnly;                        // 0x08: the frame shown
    char pad10[0x10];
    Load_1408B5E30* pLoad;                  // 0x20
    char pad28[0x2F0];
    int nFrames;                            // 0x318

    // Waits until the texture is loaded.
    void Wait() const
    {
        while (pLoad->nState != LoadState_1408B5E30::Ready)
        {
        }
    }
};
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20
struct Component_1404EDD10
{
    Filter_1408A8A20* pSource;              // 0x00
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
        const unsigned int n = static_cast<unsigned int>(nEntity);
        const unsigned long long nAt = n & 0xFFFFF;
        return nAt < static_cast<unsigned long long>(pLast - pFirst)
            && static_cast<unsigned int>(pFirst[nAt]) == n;
    }
    Pool_1404EDD10& Assure();   // 0x00000001404CC7E0
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
// An animated texture: the time passed, how long all frames take and whether it runs backwards.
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
inline const float& Clamp(const float& f, const float& fLow, const float& fHigh) { return f < fLow ? fLow : MinR(f, fHigh); }
inline float Clamp01(float f) { return Clamp(f, 0.0f, 1.0f); }

// The track, handed over as one pointer by value.
struct TrackRef_1408B5E30
{
    const Track_1408B5E30* p;               // 0x00
};

// Shows the frame of an animated texture that fits the time passed.
// 0x00000001408B5E30
bool sub_00000001408B5E30(void* pUnused, TrackRef_1408B5E30 tTrack, unsigned int nUnused)
{
    const Track_1408B5E30* const pTrack = tTrack.p;
    Registry_1404CC7E0* pRegistry = static_cast<Registry_1404CC7E0*>(sub_000000014066B4D0());
    if (!pRegistry->valid(pTrack->nEntity))
        return false;
    const Entity nEntity = pTrack->nEntity;
    Component_1404EDD10& t = pRegistry->Assure().get(nEntity);
    Filter_1408A8A20* pFilter = t.pSource;
    pFilter->Wait();
    const int nFrames = pFilter->nFrames;
    int nFrame = static_cast<int>(nFrames * Clamp01(pTrack->fTime / pTrack->fDuration));
    if (pTrack->bReverse)
        nFrame = nFrames - nFrame - 1;
    Filter_1408A8A20* const pTo = t.pSource;
    if (pTo->nOnly != nFrame)
    {
        pTo->nOnly = nFrame;
        sub_00000001408A8A20(pTo);
    }
    return true;
}
