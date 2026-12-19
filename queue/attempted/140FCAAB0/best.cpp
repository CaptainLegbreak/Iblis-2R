// Fills every element of a buffer with the xyz of one row of the owner's 4x4 matrix (the built-in one when the owner
// has none); the row is picked by the current axis table entry (|value| - 1). Always true.

extern "C" int abs(int nValue);
#pragma intrinsic(abs)

struct sub_0000000141003B10_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Vec3_140FCAAB0
{
    float x;                        // 0x00
    float y;                        // 0x04
    float z;                        // 0x08
};

struct Unk140950E60Quat
{
    float x, y, z, w;
};

struct Matrix_14104E650
{
    Unk140950E60Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_14104E650 AlignedMatrix_14104E650;
extern AlignedMatrix_14104E650 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

struct Owner_140FCAAB0
{
    char _unk0x00[0x20];
    Matrix_14104E650* pMatrix;      // 0x20
};

struct Buffer_140FCAAB0
{
    char* pData;                    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

// 0x0000000140FCAAB0
bool sub_0000000140FCAAB0(Owner_140FCAAB0* pOwner, Buffer_140FCAAB0* pBuffer)
{
    Matrix_14104E650 tMatrix = pOwner->pMatrix ? *pOwner->pMatrix : g_0000000142091C90;
    unsigned int nRow = abs(g_0000000141D26A50[g_0000000141F64F2C].nValue) - 1;
    const Vec3_140FCAAB0* pRow = (const Vec3_140FCAAB0*)&tMatrix.aRows[nRow];
    for (unsigned int i = 0; i < pBuffer->nCount; i++)
        *(Vec3_140FCAAB0*)(pBuffer->pData + i * pBuffer->nStride) = *pRow;
    return true;
}
