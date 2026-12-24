// Fills every element of a buffer with the xyz of one row of the owner's 4x4 matrix (the built-in one when the owner
// has none); the row is picked by the current axis table entry (|value| - 1). Always true.

extern "C" int abs(int nValue);
#pragma intrinsic(abs)

struct sub_0000000140F7F840_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Vec3_140F467E0
{
    float x;                        // 0x00
    float y;                        // 0x04
    float z;                        // 0x08
};

struct Unk1408DF570Quat
{
    float x, y, z, w;
};

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 AlignedMatrix_140FCA380;
extern AlignedMatrix_140FCA380 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

struct Owner_140F467E0
{
    char _unk0x00[0x20];
    Matrix_140FCA380* pMatrix;      // 0x20
};

struct Buffer_140F467E0
{
    char* pData;                    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

// 0x0000000140F467E0
bool sub_0000000140F467E0(Owner_140F467E0* pOwner, Buffer_140F467E0* pBuffer)
{
    Matrix_140FCA380 tMatrix = pOwner->pMatrix ? *pOwner->pMatrix : g_0000000141FA2680;
    unsigned int nRow = abs(g_0000000141C37830[g_0000000141E75CBC].nValue) - 1;
    const Vec3_140F467E0* pRow = (const Vec3_140F467E0*)&tMatrix.aRows[nRow];
    for (unsigned int i = 0; i < pBuffer->nCount; i++)
        *(Vec3_140F467E0*)(pBuffer->pData + i * pBuffer->nStride) = *pRow;
    return true;
}
