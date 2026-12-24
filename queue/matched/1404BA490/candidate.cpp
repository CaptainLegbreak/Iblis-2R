struct __declspec(align(16)) Matrix_1404BA490 {
    float m[4][4];
};

#pragma pack(push, 4)
struct Transform_1404BA490 {
    Matrix_1404BA490 tCurrent;     // 0x00
    Matrix_1404BA490 tLatest;      // 0x40
    Matrix_1404BA490 tPrevious;    // 0x80
    unsigned int nFlags;           // 0xC0
};
#pragma pack(pop)

// 0x00000001404BA490
void sub_00000001404BA490(Transform_1404BA490* pTransform, const Matrix_1404BA490* pMatrix)
{
    pTransform->tCurrent = *pMatrix;
    if ((pTransform->nFlags & 0xFFFFF) == 0xFFFFF) {
        pTransform->tPrevious = pTransform->tLatest;
        pTransform->tLatest = *pMatrix;
    }
}
