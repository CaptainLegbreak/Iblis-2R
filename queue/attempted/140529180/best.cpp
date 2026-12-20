#include <xmmintrin.h>

struct Record_140538160
{
    unsigned long long nId;                 // 0x00
    char aUnk08[0x30];
    float fHeight;                          // 0x38
    char aUnk3C[0x2B0 - 0x3C];
};

struct RecordArray_140538160
{
    Record_140538160* pRecords;             // 0x00
    unsigned long long nCount;              // 0x08
};
// 0x0000000140538160
static __declspec(noinline) Record_140538160* sub_0000000140538160(const RecordArray_140538160* pArray, const unsigned long long* pKey)
{
    Record_140538160* pFirst = pArray->pRecords;
    Record_140538160* pLast = pFirst + pArray->nCount;
    while (pFirst != pLast)
    {
        Record_140538160* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nId < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

struct Vector3_140529180
{
    float x;
    float y;
    float z;
};

struct Tile_140529180
{
    char aUnk00[0x60];
    int nX;                                 // 0x60
    int nY;                                 // 0x64
    char aUnk68[0x1B8 - 0x68];
    unsigned long long nId;                 // 0x1B8
};

struct World_140529180
{
    char aUnk00[0x68];
    RecordArray_140538160 tRecords;         // 0x68

    Record_140538160* End()
    {
        return tRecords.pRecords + tRecords.nCount;
    }
    Record_140538160* Find(const unsigned long long& nId)
    {
        Record_140538160* pEnd = End();
        Record_140538160* pRecord = sub_0000000140538160(&tRecords, &nId);
        if (pRecord == pEnd || nId < pRecord->nId)
            return pEnd;
        return pRecord;
    }
    Vector3_140529180 GetPosition(const Tile_140529180* pTile, int nDX, int nDY);
};

// World position of a point in a tile: ten units per cell, raised along the view axis by the tile's height record.
// 0x0000000140529180
Vector3_140529180 World_140529180::GetPosition(const Tile_140529180* pTile, int nDX, int nDY)
{
    __declspec(align(16)) float aPos[4];
    aPos[0] = (float)(pTile->nX + nDX) * 10.0f;
    aPos[1] = 0.0f;
    aPos[2] = (float)(pTile->nY + nDY) * 10.0f;
    aPos[3] = 0.0f;
    Record_140538160* pRecord = Find(pTile->nId);
    if (pRecord != End())
    {
        const __m128 vUp = _mm_set_ps(0.0f, 0.0f, 1.0f, 0.0f);
        const __m128 vAxis = _mm_set_ps(-0.0f, 0.61237246f, 0.49999994f, 0.61237246f);
        __m128 v = _mm_mul_ps(_mm_mul_ps(_mm_set1_ps(pRecord->fHeight), vUp), vAxis);
        v = _mm_add_ps(v, _mm_shuffle_ps(v, v, 0xB1));
        v = _mm_add_ps(_mm_shuffle_ps(v, v, 0x4E), v);
        const float fLift = _mm_cvtss_f32(v) * 4.0f;
        _mm_store_ps(aPos, _mm_add_ps(_mm_load_ps(aPos), _mm_mul_ps(_mm_set1_ps(fLift), vAxis)));
    }
    return *(Vector3_140529180*)aPos;
}
