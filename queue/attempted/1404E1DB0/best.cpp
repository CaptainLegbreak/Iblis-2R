#include <cmath>
struct Animation_1404E1DB0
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
// 0x0000000140E0AD60
static __declspec(noinline) void sub_0000000140E0AD60(Animation_1404E1DB0* pAnim)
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
// 0x0000000140E0B020
static __declspec(noinline) float sub_0000000140E0B020(Animation_1404E1DB0* pAnim)
{
    float fPosition = pAnim->fDelta;
    if (fPosition != 0.0f)
    {
        fPosition = fPosition * pAnim->fRate + pAnim->fPosition;
        pAnim->fPosition = fPosition;
        if (fPosition < 0.0f)
        {
            if (!pAnim->nCount || pAnim->nIndex > 0)
                sub_0000000140E0AD60(pAnim);
        }
        else if (fPosition >= pAnim->fLength)
        {
            if (!pAnim->nCount || pAnim->nIndex < pAnim->nCount - 1)
                sub_0000000140E0AD60(pAnim);
        }
        pAnim->fDelta = 0.0f;
    }
    return pAnim->fPosition;
}

struct Component_1401AF600
{
    char unk0x00[0x10];
    Animation_1404E1DB0* pAnim;             // 0x10

    float GetPosition() const
    {
        float fResult = 0.0f;
        if (Animation_1404E1DB0* p = pAnim)
        {
            const float fPosition = sub_0000000140E0B020(p);
            fResult = fPosition < 0.0f ? 0.0f : fPosition > p->fLength ? p->fLength : fPosition;
        }
        return fResult;
    }
    float GetLength() const
    {
        float fResult = 0.0f;
        if (Animation_1404E1DB0* p = pAnim)
            fResult = p->fLength;
        return fResult;
    }
};
struct Registry_1401B19B0;
enum class Entity : unsigned int {};
void* sub_00000001406DB100();   // 0x00000001406DB100
Component_1401AF600* sub_00000001401AF600(Registry_1401B19B0* pRegistry, Entity nEntity);   // 0x00000001401AF600

struct EntityList_1405F5360
{
    char unk0x00[0xA8];
    Entity nEntity;                         // 0xA8
};
struct Group_1405F5360
{
    EntityList_1405F5360* pList;            // 0x00
    char pad08[0x1E8 - 0x08];
};
extern Group_1405F5360 g_0000000141E1EA88[];   // 0x0000000141E1EA88

struct Panel_1404E1DB0
{
    char unk0x000[0xE50];
    int nGroup;                             // 0xE50
};

inline bool AtEnd_1404E1DB0(const Component_1401AF600* pAnimated)
{
    if (pAnimated)
        return std::fabs(pAnimated->GetPosition() - pAnimated->GetLength()) < 0.1f;
    return true;
}

inline bool IsFinished_1404E1DB0(int nGroup)
{
    const Entity nEntity = g_0000000141E1EA88[nGroup].pList->nEntity;
    Registry_1401B19B0* pRegistry = (Registry_1401B19B0*)sub_00000001406DB100();
    Component_1401AF600* pAnimated = sub_00000001401AF600(pRegistry, nEntity);
    return AtEnd_1404E1DB0(pAnimated);
}

// Whether the panel's model has no animation left to play.
// 0x00000001404E1DB0
bool sub_00000001404E1DB0(Panel_1404E1DB0* pThis)
{
    const int nGroup = pThis->nGroup;
    if ((unsigned int)nGroup <= 0x40)
        return IsFinished_1404E1DB0(nGroup);
    return true;
}
