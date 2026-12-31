#include <emmintrin.h>
struct Row_140FB13C0
{
    char a00[0x11C];
    float fValue;                // 0x11C
    char a120[0x1F8 - 0x120];
};
struct Rows_140FB13C0
{
    const Row_140FB13C0* pData;
    unsigned int nCount;
};
struct Table_140FB13C0
{
    char a00[0x2B0];
    Rows_140FB13C0 tRows;        // 0x2B0
};
struct Context_140FB13C0
{
    void* p00;
    const Table_140FB13C0* pTable;   // 0x08
};
struct Output_140FB13C0
{
    float* pData;
    unsigned int nCount;
};
struct Input_140FB13C0
{
    const char* pData;           // 0x00
    unsigned int nCount;         // 0x08
    unsigned int nStride;        // 0x0C
};
__forceinline Rows_140FB13C0 MakeRows(const Row_140FB13C0* pData, const unsigned int nCount)
{
    Rows_140FB13C0 t;
    t.pData = pData;
    t.nCount = nCount;
    return t;
}
__forceinline const float& Pick(const Rows_140FB13C0& t, const unsigned int i, const float& fNone)
{
    const float* const pValue = &t.pData[i].fValue;
    return i < t.nCount ? *pValue : fNone;
}
// Fills an array of floats with the value of the row that each entry of the input names; a row that isn't there gives 0.
// 0x0000000140FB13C0
void sub_0000000140FB13C0(Output_140FB13C0* pOutput, const Input_140FB13C0* pInput, const Context_140FB13C0* pContext)
{
    const Input_140FB13C0*& pSource = pInput;      // a reference to the argument; without it one jump goes to the loop's test
    Rows_140FB13C0 tFound = { nullptr, 0 };
    unsigned int nLast = 0;
    if (pContext && pContext->pTable)
    {
        const Table_140FB13C0* const pTable = pContext->pTable;
        tFound = MakeRows(pTable->tRows.pData, pTable->tRows.nCount);
        nLast = pTable->tRows.nCount;      // no row yet
    }
    const Rows_140FB13C0 tRows = tFound;
    const float fNone = 0.0f;
    const __m128 vZero = _mm_set_ss(0.0f);
    float f = _mm_cvtss_f32(_mm_move_ss(vZero, vZero));
    const char* p = pSource->pData;
    float* q = pOutput->pData;
    float* const pEnd = q + pOutput->nCount;
    for (; q < pEnd; ++q)
    {
        const unsigned int nRow = *(const unsigned int*)p;
        if (nRow != nLast)
        {
            nLast = nRow;
            f = Pick(tRows, nRow, fNone);
        }
        *q = f;
        p += pSource->nStride;
    }
}
