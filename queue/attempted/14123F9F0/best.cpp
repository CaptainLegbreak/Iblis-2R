// Recomputes a widget's cached size from its flag and its child.
struct Child_14123F9F0
{
    void* pVtable;
    void* pData;
};

struct ChildRef_14123F9F0
{
    Child_14123F9F0* pChild;
    int Measure();   // 0x0000000140A6CFB0
};

struct Widget_14123F9F0
{
    void* pVtable;
    ChildRef_14123F9F0 tChild;
    bool bFlag; char aPad11[3];
    int nSize;
    int Update();
};

// 0x000000014123F9F0
int Widget_14123F9F0::Update()
{
    int nSize0 = bFlag ? 2 : 0;
    if (tChild.pChild && tChild.pChild->pData)
        nSize = tChild.Measure() + nSize0;
    else
        nSize = nSize0;
    return nSize;
}
