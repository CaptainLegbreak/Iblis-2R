struct sub_0000000140667940_Rect
{
    sub_0000000140667940_Rect() = default;
    sub_0000000140667940_Rect(void* pNewOrigin, int nNewWidth, int nNewHeight) : pOrigin(pNewOrigin), nWidth(nNewWidth), nHeight(nNewHeight) {}
    void* pOrigin;
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct sub_0000000140667940_Node
{
    char aUnk00[0x30];
    sub_0000000140667940_Node* pParent;     // 0x30
    char aUnk38[0x1A];
    bool bInherit;                          // 0x52
    char aUnk53[0x1D];
    sub_0000000140667940_Rect tRect;    // 0x70

    sub_0000000140667940_Rect GetRect();
};

// 0x0000000140667940
sub_0000000140667940_Rect sub_0000000140667940_Node::GetRect()
{
    if (bInherit)
    {
        sub_0000000140667940_Rect tParent = pParent->GetRect();
        return sub_0000000140667940_Rect(nullptr, tParent.nWidth, tParent.nHeight);
    }
    return tRect;
}
