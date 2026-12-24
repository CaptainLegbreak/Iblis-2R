// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

struct Animation_1408B24B0
{
    char unk0x00[0x88];
    float fDelta;                           // 0x88
    float fPosition;                        // 0x8C
    float fRate;                            // 0x90
    float fLength;                          // 0x94
    int nIndex;                             // 0x98
    int nCount;                             // 0x9C
};

// Folds a position outside the current loop back into range, stepping the loop index.
// 0x0000000140D86A90
static __declspec(noinline) void sub_0000000140D86A90(Animation_1408B24B0* pAnim)
{
    const float fPosition = pAnim->fPosition;
    const float fLength = pAnim->fLength;
    const int nOld = pAnim->nIndex;
    const int nCount = pAnim->nCount;
    int nIndex = nOld + (int)(fPosition / fLength);
    if (fPosition < 0.0f)
        --nIndex;
    if (nCount)
        nIndex = nIndex < 0 ? 0 : nIndex >= nCount ? nCount - 1 : nIndex;
    const int nStep = nIndex - nOld;
    if (nStep)
    {
        pAnim->nIndex = nIndex;
        pAnim->fPosition = fPosition - (float)nStep * fLength;
    }
}

// Applies the pending time step and returns the position.
// 0x0000000140D86D50
static __declspec(noinline) float sub_0000000140D86D50(Animation_1408B24B0* pAnim)
{
    float fPosition = pAnim->fDelta;
    if (fPosition != 0.0f)
    {
        fPosition = fPosition * pAnim->fRate + pAnim->fPosition;
        pAnim->fPosition = fPosition;
        if (fPosition < 0.0f)
        {
            if (!pAnim->nCount || pAnim->nIndex > 0)
                sub_0000000140D86A90(pAnim);
        }
        else if (fPosition >= pAnim->fLength)
        {
            if (!pAnim->nCount || pAnim->nIndex < pAnim->nCount - 1)
                sub_0000000140D86A90(pAnim);
        }
        pAnim->fDelta = 0.0f;
    }
    return pAnim->fPosition;
}

enum class Entity : unsigned int {};
struct Component_140171CB0
{
    char unk0x00[0x10];
    Animation_1408B24B0* pAnim;             // 0x10
    char unk0x18[0x250 - 0x18];

    float GetPosition() const
    {
        float fResult = 0.0f;
        if (Animation_1408B24B0* p = pAnim)
        {
            const float fPosition = sub_0000000140D86D50(p);
            fResult = fPosition < 0.0f ? 0.0f : fPosition > p->fLength ? p->fLength : fPosition;
        }
        return fResult;
    }
    float GetLength() const { return pAnim ? pAnim->fLength : 0.0f; }
};
using Pool_140171CB0 = entt::basic_storage<Entity, Component_140171CB0>;

struct Registry_140174060
{
    Pool_140171CB0& Assure();   // 0x0000000140174060
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

// The time left in the entity's current animation loop.
// 0x00000001408B24B0
float sub_00000001408B24B0(Entity nEntity)
{
    Pool_140171CB0& tPool = ((Registry_140174060*)sub_000000014066B4D0())->Assure();
    const Component_140171CB0* pAnimated = &tPool.get(nEntity);
    __assume(pAnimated != nullptr);
    const Component_140171CB0& tAnimated = *pAnimated;
    float fLength = 0.0f;
    float fPosition = 0.0f;
    if (Animation_1408B24B0* pAnim = tAnimated.pAnim)
    {
        fLength = pAnim->fLength;
        const float fNow = sub_0000000140D86D50(pAnim);
        fPosition = fNow < 0.0f ? 0.0f : fNow > pAnim->fLength ? pAnim->fLength : fNow;
    }
    return fLength - fPosition;
}
