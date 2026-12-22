// Fills a stream of directions from a stream of ids: each id's record gives a vector, stored negated; ids with no record
// use a null record. An id equal to the last one repeats its vector, and the run is written when it ends.
#include <intrin.h>
#include <xmmintrin.h>

extern int g_0000000141D38140;   // 0x0000000141D38140, no id

struct Vector3_14100B9D0
{
    float x;
    float y;
    float z;
};
extern const Vector3_14100B9D0 g_0000000141D38150;   // 0x0000000141D38150

struct Shape_14100B9D0
{
    void* apSlots[11];
    Vector3_14100B9D0* pAxis;               // 0x58
};
struct Pages_14100B9D0
{
    char unk0x000[0x1D8];
    Shape_14100B9D0*** pPages;              // 0x1D8, 0x200 records a page
};
struct Owner_14100B9D0
{
    char unk0x00[0x10];
    Pages_14100B9D0* pPages;                // 0x10
};
struct Context_14100B9D0
{
    char unk0x00[0x98];
    Owner_14100B9D0* pOwner;                // 0x98

    __forceinline Shape_14100B9D0** GetShape(int nId) const
    {
        if (nId < 0)
            return nullptr;
        Shape_14100B9D0** pShape = &pOwner->pPages->pPages[(unsigned int)nId >> 9][nId & 0x1FF];
        return *pShape ? pShape : nullptr;
    }
};
struct Ids_14100B9D0
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline const int& operator[](unsigned int i) const { return *(const int*)(pData + i * nStride); }
};
struct Vectors_14100B9D0
{
    Vector3_14100B9D0* pData;               // 0x00
};

__forceinline float Negate(float f)
{
    return _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(f), _mm_set_ss(-0.0f)));
}

// 0x000000014100B9D0
void sub_000000014100B9D0(Vectors_14100B9D0* pOut, const Ids_14100B9D0* pIds, const Context_14100B9D0* pContext)
{
    const unsigned int nCount = pIds->nCount;
    int nLast = -1;
    Vector3_14100B9D0 vLast = g_0000000141D38150;
    unsigned int nFirst = 0xFFFFFFFF;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const int& nId = (*pIds)[i];
        if (nLast != nId)
        {
            nLast = nId;
            if (nFirst != (unsigned int)g_0000000141D38140)
            {
                Vector3_14100B9D0* pData = pOut->pData;
                while (nFirst <= i)
                    pData[nFirst++] = vLast;
            }
            const Vector3_14100B9D0* pAxis = (*pContext->GetShape(nId))->pAxis;
            nFirst = i;
            vLast.x = Negate(pAxis->x);
            vLast.y = Negate(pAxis->y);
            vLast.z = Negate(pAxis->z);
        }
    }
    if (nFirst < nCount)
    {
        Vector3_14100B9D0* pFirst = &pOut->pData[nFirst];
        *pFirst = vLast;
        __movsd((unsigned long*)(pFirst + 1), (const unsigned long*)pFirst, ((unsigned long long)(nCount - nFirst) * sizeof(Vector3_14100B9D0) - sizeof(Vector3_14100B9D0)) / 4);
    }
}
