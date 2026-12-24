#include <xmmintrin.h>

struct Record_140698830
{
    __m128 aRows[13];
    __m128& Position() { return aRows[7]; }
};

// Sparse set part of the table (pages of 256 slots).
struct Sparse_140698650
{
    char pad00[0x08];
    unsigned int** ppPages;
    unsigned int** ppPagesEnd;

    unsigned int& SparseRef(unsigned int nEntity) const
    {
        return ppPages[((unsigned long long)nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
};

struct Table_140698830 : Sparse_140698650
{
    char pad18[0x38 - 0x18];
    Record_140698830* pRecords;             // 0x38
};

struct Registry_14066B4D0;
Table_140698830* sub_0000000140175400(void* pSource);   // 0x0000000140175400
// iblis: differs the table, seen with the record type this unit reads
Registry_14066B4D0* sub_000000014066B4D0(void* pThis);   // 0x000000014066B4D0

struct Float3_140698830
{
    float x, y, z;
};

inline void StoreFloat3_140698830(Float3_140698830* pDest, __m128 v)
{
    _mm_store_ss(&pDest->x, v);
    _mm_store_ss(&pDest->y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&pDest->z, _mm_shuffle_ps(v, v, 0xAA));
}

struct Object_140698830
{
    char pad00[0xA8];
    unsigned int nEntity;                   // 0xA8

    Float3_140698830 sub_0000000140698830();
};

// The position of the object's entity, read from a copy of its record.
// 0x0000000140698830
Float3_140698830 Object_140698830::sub_0000000140698830()
{
    Table_140698830* pTable = sub_0000000140175400(sub_000000014066B4D0(this));
    Record_140698830 tRecord = pTable->pRecords[pTable->SparseRef(nEntity)];
    Float3_140698830 tResult;
    StoreFloat3_140698830(&tResult, tRecord.Position());
    return tResult;
}
