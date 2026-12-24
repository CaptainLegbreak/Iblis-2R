// Walks a component group's entities from last to first and, for each one whose handle is live, whose record is
// unclaimed and of the wanted type, keeps the nearest one to the query point that lies inside the record's radius.
#include <xmmintrin.h>

struct Record_1405565C0
{
    int nType;                              // 0x00
    float fRadius;                          // 0x04
    unsigned int dwOwner;                   // 0x08  low 20 bits all set: unclaimed
};

struct Slot_1405565C0
{
    unsigned int nIndex : 20;
    unsigned int nGeneration : 12;
};

struct Registry_1405565C0
{
    char pad00[0x08];
    Slot_1405565C0** ppPagesFirst;          // 0x08
    Slot_1405565C0** ppPagesLast;           // 0x10
    char pad18[0x20];
    Record_1405565C0* pRecords;             // 0x38
};

struct Component_1405565C0
{
    char pad00[0x70];
    __m128 vPosition;                       // 0x70
    char pad80[0x50];
};

struct Group_1405565C0
{
    char pad00[0x20];
    unsigned int* pHandlesFirst;            // 0x20
    unsigned int* pHandlesLast;             // 0x28
    char pad30[0x08];
    Component_1405565C0* pComponents;       // 0x38
};

struct Transform_1405565C0
{
    char pad00[0x70];
    __m128 vPosition;                       // 0x70
};

struct Closure_1405565C0
{
    int* pType;
    Transform_1405565C0* pQuery;
    float* pBestDistance;
    unsigned int* pBestHandle;
};

struct View_1405565C0
{
    Registry_1405565C0* pRegistry;          // 0x00
    Group_1405565C0* pGroup;                // 0x08
    char pad10[0x08];
    void* pActive;                          // 0x18

    void sub_00000001405565C0(const Closure_1405565C0& tClosure);
};

static inline Record_1405565C0* Find_1405565C0(Registry_1405565C0* pRegistry, unsigned int nHandle)
{
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pRegistry->ppPagesLast - pRegistry->ppPagesFirst))
    {
        Slot_1405565C0* pPage = pRegistry->ppPagesFirst[nPage];
        if (pPage)
        {
            unsigned int nSlot = nHandle & 0xFF;
            if (pPage[nSlot].nIndex != 0xFFFFF)
                return &pRegistry->pRecords[*(unsigned int*)&pPage[nSlot]];
        }
    }
    return nullptr;
}

// 0x00000001405565C0
void View_1405565C0::sub_00000001405565C0(const Closure_1405565C0& tClosure)
{
    if (!pActive)
        return;
    Group_1405565C0* pThisGroup = pGroup;
    for (unsigned long long i = pThisGroup->pHandlesLast - pThisGroup->pHandlesFirst; i; --i)
    {
        unsigned int nHandle = pThisGroup->pHandlesFirst[i - 1];
        Record_1405565C0* pRecord = Find_1405565C0(pRegistry, nHandle);
        if (!pRecord)
            continue;
        Component_1405565C0* pComponent = &pThisGroup->pComponents[i - 1];
        if ((pRecord->dwOwner & 0xFFFFF) != 0xFFFFF)
            continue;
        if (pRecord->nType != *tClosure.pType)
            continue;
        __m128 vDelta = _mm_sub_ps(pComponent->vPosition, tClosure.pQuery->vPosition);
        vDelta = _mm_mul_ps(vDelta, vDelta);
        __m128 vYZ = _mm_shuffle_ps(vDelta, vDelta, _MM_SHUFFLE(2, 1, 2, 1));
        float fDistance = _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(vDelta, vYZ), _mm_shuffle_ps(vYZ, vYZ, _MM_SHUFFLE(1, 1, 1, 1))));
        float* pBestDistance = tClosure.pBestDistance;
        if (pRecord->fRadius * pRecord->fRadius > fDistance && *pBestDistance > fDistance)
        {
            *tClosure.pBestHandle = nHandle;
            *pBestDistance = fDistance;
        }
    }
}
