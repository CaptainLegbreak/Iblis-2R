// A search callback (a lambda's body, written as its closure): for an entity within the radius of the origin whose
// table row has the wanted type, collects its id, and keeps the farthest one seen as the best.
#include <xmmintrin.h>

#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xBB];
    int nLinked;                            // 0xBB
    char unk0xBF[0xC7 - 0xBF];
    int nValue;                             // 0xC7
    char unk0xCB[0x138 - 0xCB];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char unk0x00[0x4E0];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0

struct Element_14009C760 { unsigned int a; };
struct Array_14009C760;
void sub_000000014009C760(Array_14009C760* pThis, unsigned long long nRequired);   // 0x000000014009C760

struct Array_14009C760
{
    Element_14009C760* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    void PushBack(unsigned int nValue)
    {
        if (nCount == nCapacity)
            sub_000000014009C760(this, nCapacity + 1);
        pData[nCount].a = nValue;
        ++nCount;
    }
};

struct Transform_140176CC0
{
    char _unk0x00[0x70];
    __m128 vPosition;                       // 0x70
};

struct Entity_140176CC0
{
    void* pObject;                          // 0x00
    char _unk0x08[0x08];
    int nId;                                // 0x10
};

struct Candidate_140176CC0
{
    Entity_140176CC0* pEntity;
    Transform_140176CC0* pTransform;
};

inline Record_14009AA00* GetRecord(const int& nIndex)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (nRecords && nIndex >= 0 && nIndex < nRecords)
        return &pTables->pRecords[nIndex];
    return nullptr;
}

struct Closure_140176CC0
{
    Transform_140176CC0* pOrigin;
    float* pRadiusSquared;
    int* pType;
    Array_14009C760* pFound;
    float* pBestDistance;
    int* pBestId;

    void operator()(const Candidate_140176CC0& tCandidate) const;
};

// 0x0000000140176CC0
void Closure_140176CC0::operator()(const Candidate_140176CC0& tCandidate) const
{
    Entity_140176CC0* pEntity = tCandidate.pEntity;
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
