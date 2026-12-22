struct Vector3_140E19470
{
    float a[3];
};
struct Triplet_140E19470
{
    unsigned char a[3];
};

// A quantised mesh: a scale and an offset, and one block with a quarter of single bytes and then the byte triplets.
#pragma pack(push, 4)
struct Data_140E19470
{
    int nFormat;                            // 0x00
    Vector3_140E19470 tScale;                // 0x04
    Vector3_140E19470 tOffset;               // 0x10
    int nSize;                              // 0x1C
    unsigned char* pData;                   // 0x20
};
#pragma pack(pop)
struct Mesh_140E19470
{
    void* p00;
    Data_140E19470* pData;                   // 0x08
};

// Reorders the axes and applies a scale and an offset.
// 0x0000000140E19470
void sub_0000000140E19470(Mesh_140E19470* pMesh, int nUnused, const float* pScale, const float* pOffset, const int* pOrder)
{
    Data_140E19470* pData = pMesh->pData;
    float aScale[16];
    float aOffset[16];
    *(Vector3_140E19470*)aScale = pData->tScale;
    *(Vector3_140E19470*)aOffset = pData->tOffset;
    const int nCount = pData->nSize >> 2;
    for (int i = 0; i < 3; ++i)
    {
        const int nAxis = pOrder[i];
        const float fScale = aScale[nAxis] * pScale[i];
        const float fOffset = aOffset[nAxis];
        pData->tScale.a[i] = fScale;
        pData->tOffset.a[i] = fOffset * pScale[i] + pOffset[i];
    }
    unsigned char* p = pData->pData + nCount;
    for (int i = 0; i < nCount; ++i)
    {
        unsigned char aOld[16];
        *(Triplet_140E19470*)aOld = *(Triplet_140E19470*)p;
        p[0] = aOld[pOrder[0]];
        p[1] = aOld[pOrder[1]];
        p[2] = aOld[pOrder[2]];
        p += 3;
    }
}
