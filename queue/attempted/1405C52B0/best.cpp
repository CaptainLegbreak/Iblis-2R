// Searches the owner's handles, newest first, for the nearest live object whose entry has the wanted id and
// lies within that entry's radius, keeping the closest one found so far.
#include <xmmintrin.h>

struct Record_1405C52B0
{
    char _unk0x00[0x70];
    __m128 vPosition;                       // 0x70
    char _unk0x80[0xD0 - 0x80];
};

struct Pool_1405C52B0
{
    void* _unk0x00;
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
    char _unk0x18[0x38 - 0x18];
    Record_1405C52B0* pRecords;             // 0x38
};

struct Entry_1405C52B0
{
    int nId;                                // 0x00
    float fRadius;                          // 0x04
    unsigned int nHandle;                   // 0x08
};

struct Owner_1405C52B0
{
    char _unk0x00[0x20];
    unsigned int* pHandlesBegin;            // 0x20
    unsigned int* pHandlesEnd;              // 0x28
    char _unk0x30[0x38 - 0x30];
    Entry_1405C52B0* pEntries;              // 0x38
};

struct Searcher_1405C52B0
{
    Owner_1405C52B0* pOwner;                // 0x00
    Pool_1405C52B0* pPool;                  // 0x08
    void* _unk0x10;
    void* pActive;                          // 0x18
};

struct Closure_1405C52B0
{
    int* pId;
    Record_1405C52B0* pOrigin;
    float* pBestDistance;
    unsigned int* pBestHandle;
};

// 0x00000001405C52B0
void sub_00000001405C52B0(Searcher_1405C52B0* pThis, Closure_1405C52B0* pClosure)
{
    if (!pThis->pActive)
        return;
    Owner_1405C52B0* pOwner = pThis->pOwner;
    for (unsigned long long n = pOwner->pHandlesEnd - pOwner->pHandlesBegin; n; --n)
    {
        unsigned int nHandle = pOwner->pHandlesBegin[n - 1];
        Pool_1405C52B0* pPool = pThis->pPool;
        unsigned long long nPage = (nHandle >> 8) & 0xFFF;
        if (nPage >= (unsigned long long)(pPool->pPagesEnd - pPool->pPagesBegin))
            continue;
        unsigned int* pPage = pPool->pPagesBegin[nPage];
        if (!pPage)
            continue;
        if ((pPage[(unsigned char)nHandle] & 0xFFFFF) == 0xFFFFF)
            continue;
        Record_1405C52B0* pRecord = &pPool->pRecords[pPage[(unsigned char)nHandle]];
        Entry_1405C52B0* pEntry = &pOwner->pEntries[n - 1];
        if ((pEntry->nHandle & 0xFFFFF) != 0xFFFFF)
            continue;
        if (pEntry->nId != *pClosure->pId)
            continue;
        __m128 vDelta = _mm_sub_ps(pRecord->vPosition, pClosure->pOrigin->vPosition);
        vDelta = _mm_mul_ps(vDelta, vDelta);
        __m128 vYZ = _mm_shuffle_ps(vDelta, vDelta, _MM_SHUFFLE(2, 1, 2, 1));
        float fDistance = _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(vDelta, vYZ), _mm_shuffle_ps(vYZ, vYZ, _MM_SHUFFLE(1, 1, 1, 1))));
        if (pEntry->fRadius * pEntry->fRadius > fDistance && *pClosure->pBestDistance > fDistance)
        {
            *pClosure->pBestHandle = nHandle;
            *pClosure->pBestDistance = fDistance;
        }
    }
}
