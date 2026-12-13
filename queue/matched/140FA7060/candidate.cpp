struct Matrix_140FA7060
{
    float m[4][4];
};

struct Target_140FA7060
{
    char unk0x00[0x1C];
    Matrix_140FA7060 transform;             // 0x1C
};

struct Node_140FA7060
{
    char unk0x00[0x18];
    Matrix_140FA7060 transform;             // 0x18
    char unk0x58[0xF8 - 0x58];
    Target_140FA7060* pTarget;              // 0xF8
};

void sub_000000014104E6B0(Node_140FA7060* pNode);   // 0x000000014104E6B0

// 0x0000000140FA7060
void sub_0000000140FA7060(Node_140FA7060* pNode)
{
    sub_000000014104E6B0(pNode);
    if (Target_140FA7060* pTarget = pNode->pTarget)
    {
        Matrix_140FA7060 transform = pNode->transform;
        pTarget->transform = transform;
    }
}
