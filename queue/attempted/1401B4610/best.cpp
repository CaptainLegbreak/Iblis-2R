// A search callback (a lambda's body, written as its closure): for an entity within the radius of the origin whose
// table row has the wanted type, collects its id, and keeps the farthest one seen as the best.
#include <xmmintrin.h>

#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xBB];
    int nLinked;                            // 0xBB
    char unk0xBF[0xC7 - 0xBF];
    int nValue;                             // 0xC7
    char unk0xCB[0x138 - 0xCB];
};
#pragma pack(pop)

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70

struct Element_1400AD4E0 { unsigned int a; };
struct Array_1400AD4E0;
void sub_00000001400AD4E0(Array_1400AD4E0* pThis, unsigned long long nRequired);   // 0x00000001400AD4E0

struct Array_1400AD4E0
{
    Element_1400AD4E0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    void PushBack(unsigned int nValue)
    {
        if (nCount == nCapacity)
            sub_00000001400AD4E0(this, nCapacity + 1);
        pData[nCount].a = nValue;
        ++nCount;
    }
};

struct Transform_1401B4610
{
    char _unk0x00[0x70];
    __m128 vPosition;                       // 0x70
};

struct Entity_1401B4610
{
    void* pObject;                          // 0x00
    char _unk0x08[0x08];
    int nId;                                // 0x10
};

struct Candidate_1401B4610
{
    Entity_1401B4610* pEntity;
    Transform_1401B4610* pTransform;
};

inline Record_1400AB780* GetRecord(const int& nIndex)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (nRecords && nIndex >= 0 && nIndex < nRecords)
        return &pTables->pRecords[nIndex];
    return nullptr;
}

struct Closure_1401B4610
{
    Transform_1401B4610* pOrigin;
    float* pRadiusSquared;
    int* pType;
    Array_1400AD4E0* pFound;
    float* pBestDistance;
    int* pBestId;

    void operator()(const Candidate_1401B4610& tCandidate) const;
};

// 0x00000001401B4610
void Closure_1401B4610::operator()(const Candidate_1401B4610& tCandidate) const
{
    Entity_1401B4610* pEntity = tCandidate.pEntity;
    if (!pEntity->pObject)
        return;
    __m128 vDelta = _mm_sub_ps(pOrigin->vPosition, tCandidate.pTransform->vPosition);
    vDelta = _mm_mul_ps(vDelta, vDelta);
    __m128 vYZ = _mm_shuffle_ps(vDelta, vDelta, _MM_SHUFFLE(2, 1, 2, 1));
    float fDistance = _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(vDelta, vYZ), _mm_shuffle_ps(vYZ, vYZ, _MM_SHUFFLE(1, 1, 1, 1))));
    if (fDistance > *pRadiusSquared)
        return;
    if (GetRecord(pEntity->nId)->nValue != *pType)
        return;
    if (!pFound->nCount || fDistance > *pBestDistance)
    {
        *pBestDistance = fDistance;
        *pBestId = pEntity->nId;
    }
    pFound->PushBack(pEntity->nId);
}
