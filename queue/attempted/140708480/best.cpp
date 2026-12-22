#include <xmmintrin.h>

struct Record_140708480
{
    __m128 aRows[13];
    __m128& Position() { return aRows[7]; }
};

// Sparse set part of the table (pages of 256 slots).
struct Sparse_1407082A0
{
    char pad00[0x08];
    unsigned int** ppPages;
    unsigned int** ppPagesEnd;

    unsigned int& SparseRef(unsigned int nEntity) const
    {
        return ppPages[((unsigned long long)nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
};

struct Table_140708480 : Sparse_1407082A0
{
    char pad18[0x38 - 0x18];
    Record_140708480* pRecords;             // 0x38
};

struct Registry_1406DB100;
Table_140708480* sub_00000001401B2D50(void* pSource);   // 0x00000001401B2D50
// iblis: differs the table, seen with the record type this unit reads
Registry_1406DB100* sub_00000001406DB100(void* pThis);   // 0x00000001406DB100

struct Float3_140708480
{
    float x, y, z;
};

inline void StoreFloat3_140708480(Float3_140708480* pDest, __m128 v)
{
    _mm_store_ss(&pDest->x, v);
    _mm_store_ss(&pDest->y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&pDest->z, _mm_shuffle_ps(v, v, 0xAA));
}

struct Object_140708480
{
    char pad00[0xA8];
    unsigned int nEntity;                   // 0xA8

    Float3_140708480 sub_0000000140708480();
};

// The position of the object's entity, read from a copy of its record.
// 0x0000000140708480
Float3_140708480 Object_140708480::sub_0000000140708480()
{
    Table_140708480* pTable = sub_00000001401B2D50(sub_00000001406DB100(this));
    Record_140708480 tRecord = pTable->pRecords[pTable->SparseRef(nEntity)];
    Float3_140708480 tResult;
    StoreFloat3_140708480(&tResult, tRecord.Position());
    return tResult;
}
