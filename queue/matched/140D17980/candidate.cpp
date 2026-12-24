void sub_0000000140D32970(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140D32970

struct Child_140D17980
{
    virtual void Visit(void* pTarget);
};

struct Object_140D17980
{
    char unk0x00[0x88];
    int nChildren;                       // 0x88
    int unk0x8C;
    Child_140D17980* aChildren[1];       // 0x90
};

// Tags the target (kind 0x20, value 0x2A0), then lets every present child visit it. Always returns 0.
// 0x0000000140D17980
int sub_0000000140D17980(Object_140D17980* pThis, void* pTarget)
{
    sub_0000000140D32970(pTarget, 0, 0x20, 0x2A0);
    for (int i = 0; i < pThis->nChildren; ++i)
    {
        Child_140D17980* pChild = pThis->aChildren[i];
        if (pChild)
            pChild->Visit(pTarget);
    }
    return 0;
}
