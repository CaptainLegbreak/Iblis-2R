struct __declspec(align(16)) Matrix_140528D70 {
    float m[4][4];
};

#pragma pack(push, 4)
struct Transform_140528D70 {
    Matrix_140528D70 tCurrent;     // 0x00
    Matrix_140528D70 tLatest;      // 0x40
    Matrix_140528D70 tPrevious;    // 0x80
    unsigned int nFlags;           // 0xC0
};
#pragma pack(pop)

// 0x0000000140528D70
void sub_0000000140528D70(Transform_140528D70* pTransform, const Matrix_140528D70* pMatrix)
{
    pTransform->tCurrent = *pMatrix;
    if ((pTransform->nFlags & 0xFFFFF) == 0xFFFFF) {
        pTransform->tPrevious = pTransform->tLatest;
        pTransform->tLatest = *pMatrix;
    }
}
