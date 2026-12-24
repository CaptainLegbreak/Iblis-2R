#include <atomic>
#include <vector>

struct Resource_1408B5E30
{
    char a00[0xC8];                         // 0x00
    std::atomic<unsigned char> nState;      // 0xC8
};

struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

struct Animation_1408B5E30
{
    unsigned long long nFlags;              // 0x00
    long long nFrame;                       // 0x08
    char a10[0x10];                         // 0x10
    Resource_1408B5E30* pResource;          // 0x20
    char a28[0x2F0];                        // 0x28
    int nFrames;                            // 0x318

    bool IsReady() const
    {
        const Resource_1408B5E30* pLoaded = pResource;
        __assume(pLoaded != nullptr);
        return pLoaded->nState == 4;
    }
};

struct Entry_140892BA0
{
    void* pData;                            // 0x00
    char pad8[0x88 - 0x8];
};
struct Registry_140892BA0
{
    char pad0[0x8];
    unsigned int** ppPages;                 // 0x08
    char pad10[0x38 - 0x10];
    Entry_140892BA0* pEntries;              // 0x38
};
Registry_140892BA0* Assure(void* pContext);   // 0x00000001404CC7E0
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Entities_1408B5E30
{
    char a00[0x30];                         // 0x00
    std::vector<unsigned int> vEntities;    // 0x30

    __forceinline bool IsValid(unsigned int nEntity) const
    {
        const unsigned long long nIndex = nEntity & 0xFFFFF;
        return nIndex < vEntities.size() && vEntities[nIndex] == nEntity;
    }
};

struct Player_1408B5E30
{
    char a00[0x10];                         // 0x00
    float fTime;                            // 0x10
    char a14[4];                            // 0x14
    unsigned int nEntity;                   // 0x18
    bool bBackwards;                        // 0x1C
    char a1D[3];                            // 0x1D
    float fLength;                          // 0x20
};

inline const float& ClampOf(const float& v, const float& lo, const float& hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

// Moves the entity's animation to the frame that belongs to the player's time.
// 0x00000001408B5E30
bool sub_00000001408B5E30(void* pSystem, const Player_1408B5E30* pPlayer, void* pUnused)
{
    Entities_1408B5E30* pEntities = static_cast<Entities_1408B5E30*>(sub_000000014066B4D0());
    const unsigned int nEntity = pPlayer->nEntity;
    if (!pEntities->IsValid(nEntity))
        return false;
    Registry_140892BA0* pRegistry = Assure(pEntities);
    Animation_1408B5E30** ppAnimation = reinterpret_cast<Animation_1408B5E30**>(&pRegistry->pEntries[pRegistry->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]].pData);
    Animation_1408B5E30* pAnimation = *ppAnimation;
    while (!pAnimation->IsReady())
    {
    }
    const int nFrames = pAnimation->nFrames;
    const float fPart = pPlayer->fTime / pPlayer->fLength;
    const float fClamped = ClampOf(fPart, 0.0f, 1.0f);
    int nFrame = static_cast<int>(static_cast<float>(nFrames) * fClamped);
    if (pPlayer->bBackwards)
        nFrame = nFrames - nFrame - 1;
    pAnimation = *ppAnimation;
    if (pAnimation->nFrame != nFrame)
    {
        pAnimation->nFrame = nFrame;
        sub_00000001408A8A20(reinterpret_cast<Filter_1408A8A20*>(pAnimation));
    }
    return true;
}
