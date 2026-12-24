// Fills a stream of directions from a stream of ids: each id's record gives a vector, stored negated; ids with no record
// use a null record. An id equal to the last one repeats its vector, and the run is written when it ends.
#include <intrin.h>
#include <xmmintrin.h>

extern int g_0000000141C48F60;   // 0x0000000141C48F60, no id

struct Vector3_140F87700
{
    float x;
    float y;
    float z;
};
extern const Vector3_140F87700 g_0000000141C48F70;   // 0x0000000141C48F70

struct Shape_140F87700
{
    void* apSlots[11];
    Vector3_140F87700* pAxis;               // 0x58
};
struct Pages_140F87700
{
    char unk0x000[0x1D8];
    Shape_140F87700*** pPages;              // 0x1D8, 0x200 records a page
};
struct Owner_140F87700
{
    char unk0x00[0x10];
    Pages_140F87700* pPages;                // 0x10
};
struct Context_140F87700
{
    char unk0x00[0x98];
    Owner_140F87700* pOwner;                // 0x98

    __forceinline Shape_140F87700** GetShape(int nId) const
    {
        if (nId < 0)
            return nullptr;
        Shape_140F87700** pShape = &pOwner->pPages->pPages[(unsigned int)nId >> 9][nId & 0x1FF];
        return *pShape ? pShape : nullptr;
    }
};
struct Ids_140F87700
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline const int& operator[](unsigned int i) const { return *(const int*)(pData + i * nStride); }
};
struct Vectors_140F87700
{
    Vector3_140F87700* pData;               // 0x00
};

__forceinline float Negate(float f)
{
    return _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(f), _mm_set_ss(-0.0f)));
}

// 0x0000000140F87700
void sub_0000000140F87700(Vectors_140F87700* pOut, const Ids_140F87700* pIds, const Context_140F87700* pContext)
{
    const unsigned int nCount = pIds->nCount;
    int nLast = -1;
    Vector3_140F87700 vLast = g_0000000141C48F70;
    unsigned int nFirst = 0xFFFFFFFF;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const int& nId = (*pIds)[i];
        if (nLast != nId)
        {
            nLast = nId;
            if (nFirst != (unsigned int)g_0000000141C48F60)
            {
                Vector3_140F87700* pData = pOut->pData;
                while (nFirst <= i)
                    pData[nFirst++] = vLast;
            }
            const Vector3_140F87700* pAxis = (*pContext->GetShape(nId))->pAxis;
            nFirst = i;
            vLast.x = Negate(pAxis->x);
            vLast.y = Negate(pAxis->y);
            vLast.z = Negate(pAxis->z);
        }
    }
    if (nFirst < nCount)
    {
        Vector3_140F87700* pFirst = &pOut->pData[nFirst];
        *pFirst = vLast;
        __movsd((unsigned long*)(pFirst + 1), (const unsigned long*)pFirst, ((unsigned long long)(nCount - nFirst) * sizeof(Vector3_140F87700) - sizeof(Vector3_140F87700)) / 4);
    }
}
