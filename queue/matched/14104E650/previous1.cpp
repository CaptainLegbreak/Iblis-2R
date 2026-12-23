struct Unk140950E60Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk140950E60Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141D38130;   // 0x0000000141D38130

struct Matrix_14104E650
{
    Unk140950E60Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_14104E650 AlignedMatrix_14104E650;
extern AlignedMatrix_14104E650 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

extern const char g_00000001417B37C8[];   // 0x00000001417B37C8

struct Transform_14104E650
{
    const void* pVtbl;                  // 0x00
    Unk140950E60Quat tRotation;         // 0x08
    Matrix_14104E650 tMatrix;           // 0x18
    void* pFirst;                       // 0x58
    void* pSecond;                      // 0x60
    void* pThird;                       // 0x68
};

// Sets the vtable, the identity rotation and matrix, and clears the three pointers.
// 0x000000014104E650
Transform_14104E650* sub_000000014104E650(Transform_14104E650* pThis)
{
    pThis->pVtbl = g_00000001417B37C8;
    pThis->tRotation = g_0000000141D38130;
    pThis->tMatrix.aRows[0] = g_0000000142091C90.aRows[0];
    pThis->tMatrix.aRows[1] = g_0000000142091C90.aRows[1];
    pThis->tMatrix.aRows[2] = g_0000000142091C90.aRows[2];
    pThis->tMatrix.aRows[3] = g_0000000142091C90.aRows[3];
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pThis->pThird = nullptr;
    return pThis;
}
