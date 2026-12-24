#include <atomic>
#include <vector>

struct Resource_140927420
{
    char a00[0xC8];                         // 0x00
    std::atomic<unsigned char> nState;      // 0xC8
};

struct Filter_14091A030;
void sub_000000014091A030(Filter_14091A030* pFilter);   // 0x000000014091A030

struct Animation_140927420
{
    unsigned long long nFlags;              // 0x00
    long long nFrame;                       // 0x08
    char a10[0x10];                         // 0x10
    Resource_140927420* pResource;          // 0x20
    char a28[0x2F0];                        // 0x28
    int nFrames;                            // 0x318

    bool IsReady() const
    {
        const Resource_140927420* pLoaded = pResource;
        __assume(pLoaded != nullptr);
        return pLoaded->nState == 4;
    }
};

struct Entry_140904140
{
    void* pData;                            // 0x00
    char pad8[0x88 - 0x8];
};
struct Registry_140904140
{
    char pad0[0x8];
    unsigned int** ppPages;                 // 0x08
    char pad10[0x38 - 0x10];
    Entry_140904140* pEntries;              // 0x38
};
Registry_140904140* Assure(void* pContext);   // 0x000000014053B080
void* sub_00000001406DB100();   // 0x00000001406DB100

struct Entities_140927420
{
    char a00[0x30];                         // 0x00
    std::vector<unsigned int> vEntities;    // 0x30

    __forceinline bool IsValid(unsigned int nEntity) const
    {
        const unsigned long long nIndex = nEntity & 0xFFFFF;
        return nIndex < vEntities.size() && vEntities[nIndex] == nEntity;
    }
};

struct Player_140927420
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
// 0x0000000140927420
bool sub_0000000140927420(void* pSystem, const Player_140927420* pPlayer, void* pUnused)
{
    Entities_140927420* pEntities = static_cast<Entities_140927420*>(sub_00000001406DB100());
    const unsigned int nEntity = pPlayer->nEntity;
    if (!pEntities->IsValid(nEntity))
        return false;
    Registry_140904140* pRegistry = Assure(pEntities);
    Animation_140927420** ppAnimation = reinterpret_cast<Animation_140927420**>(&pRegistry->pEntries[pRegistry->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]].pData);
    Animation_140927420* pAnimation = *ppAnimation;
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
        sub_000000014091A030(reinterpret_cast<Filter_14091A030*>(pAnimation));
    }
    return true;
}
