// Recomputes a widget's cached size from its two flags and its child.
struct Child_14127D220
{
    void* pVtable;
    void* pData;
};

struct ChildRef_14127D220
{
    Child_14127D220* pChild;
    int Measure();   // 0x0000000140A6CFB0
};

struct Widget_14127D220
{
    void* pVtable;
    ChildRef_14127D220 tChild;
    unsigned int nFlags;
    int nSize;
    int Update();
};

// 0x000000014127D220
int Widget_14127D220::Update()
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
