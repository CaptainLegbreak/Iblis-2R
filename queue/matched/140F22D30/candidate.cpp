struct Matrix_140F22D30
{
    float m[4][4];
};

struct Target_140F22D30
{
    char unk0x00[0x1C];
    Matrix_140F22D30 transform;             // 0x1C
};

struct Node_140F22D30
{
    char unk0x00[0x18];
    Matrix_140F22D30 transform;             // 0x18
    char unk0x58[0xF8 - 0x58];
    Target_140F22D30* pTarget;              // 0xF8
};

void sub_0000000140FCA3E0(Node_140F22D30* pNode);   // 0x0000000140FCA3E0

// 0x0000000140F22D30
void sub_0000000140F22D30(Node_140F22D30* pNode)
{
    sub_0000000140FCA3E0(pNode);
    if (Target_140F22D30* pTarget = pNode->pTarget)
    {
        Matrix_140F22D30 transform = pNode->transform;
        pTarget->transform = transform;
    }
}
