struct Unk1408DF570Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk1408DF570Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141C48F50;   // 0x0000000141C48F50

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 Store_140F46D30;
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

extern const char g_00000001416C61C0[];   // 0x00000001416C61C0

struct Transform_140FCA380
{
    const void* pVtbl;                  // 0x00
    Unk1408DF570Quat tRotation;         // 0x08
    Matrix_140FCA380 tMatrix;           // 0x18
    void* pFirst;                       // 0x58
    void* pSecond;                      // 0x60
    void* pThird;                       // 0x68
};

// Sets the vtable, the identity rotation and matrix, and clears the three pointers.
// 0x0000000140FCA380
Transform_140FCA380* sub_0000000140FCA380(Transform_140FCA380* pThis)
{
    pThis->pVtbl = g_00000001416C61C0;
    pThis->tRotation = g_0000000141C48F50;
    pThis->tMatrix.aRows[0] = g_0000000141FA2680.aRows[0];
    pThis->tMatrix.aRows[1] = g_0000000141FA2680.aRows[1];
    pThis->tMatrix.aRows[2] = g_0000000141FA2680.aRows[2];
    pThis->tMatrix.aRows[3] = g_0000000141FA2680.aRows[3];
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pThis->pThird = nullptr;
    return pThis;
}
