// A quantised mesh: a scale and an offset for its 16-bit positions, and one block with the indices first and the
// positions after them.
struct Vector3_140E18A20
{
    float a[3];
};

struct Position_140E18A20
{
    short a[3];
};

struct Mesh_140E18A20
{
    int n00;                                    // 0x00
    Vector3_140E18A20 tScale;                   // 0x04
    Vector3_140E18A20 tOffset;                  // 0x10
    int nBytes;                                 // 0x1C
    short* pData;                               // 0x20
};

struct Owner_140E18A20
{
    void* p00;                                  // 0x00
    Mesh_140E18A20* pMesh;                      // 0x08

    void sub_0000000140E18A20(void* pUnused, const float* pScale, const float* pOffset, const int* pAxes);
};

// Applies a scale, an offset and an axis permutation to the mesh's quantisation and to its positions.
// 0x0000000140E18A20
void Owner_140E18A20::sub_0000000140E18A20(void* pUnused, const float* pScale, const float* pOffset, const int* pAxes)
{
    Mesh_140E18A20* m = pMesh;
    int nCount = m->nBytes >> 2;

    float aScale[16];
    float aOffset[16];
    *(Vector3_140E18A20*)aScale = m->tScale;
    *(Vector3_140E18A20*)aOffset = m->tOffset;
    for (int i = 0; i < 3; ++i)
    {
        int nAxis = pAxes[i];
        m->tScale.a[i] = aScale[nAxis] * pScale[i];
        m->tOffset.a[i] = aOffset[nAxis] * pScale[i] + pOffset[i];
    }

    Position_140E18A20* p = (Position_140E18A20*)(m->pData + nCount);
    for (int i = 0; i < nCount; ++i)
    {
        short t[16]; *(Position_140E18A20*)t = (*p);
        (*p).a[0] = t[pAxes[0]];
        (*p).a[1] = t[pAxes[1]];
        (*p).a[2] = t[pAxes[2]];
        ++p;
    }
}
