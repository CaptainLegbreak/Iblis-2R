// Recomputes a widget's cached size from its two flags and its child.
struct Child_1411A87F0
{
    void* pVtable;
    void* pData;
};

struct ChildRef_1411A87F0
{
    Child_1411A87F0* pChild;
    int Measure();   // 0x0000000140A6CFB0
};

struct Widget_1411A87F0
{
    void* pVtable;
    ChildRef_1411A87F0 tChild;
    unsigned int nFlags;
    int nSize;
    int Update();
};

// 0x00000001411A87F0
int Widget_1411A87F0::Update()
{
    int n = 0;
    if ((unsigned char)nFlags)
    {
        n = (nFlags & 1) * 2;
        if ((nFlags >> 1) & 1)
            n += 2;
    }
    if (tChild.pChild && tChild.pChild->pData)
        n += tChild.Measure();
    nSize = n;
    return n;
}
