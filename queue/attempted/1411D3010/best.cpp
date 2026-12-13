// Recomputes a widget's cached size from its flag and its child.
struct Child_1411D3010
{
    void* pVtable;
    void* pData;
};

struct ChildRef_1411D3010
{
    Child_1411D3010* pChild;
    int Measure();   // 0x0000000140A6CFB0
};

struct Widget_1411D3010
{
    void* pVtable;
    ChildRef_1411D3010 tChild;
    bool bFlag; char aPad11[3];
    int nSize;
    int Update();
};

// 0x00000001411D3010
int Widget_1411D3010::Update()
{
    int nSize0 = bFlag ? 2 : 0;
    if (tChild.pChild && tChild.pChild->pData)
        nSize = tChild.Measure() + nSize0;
    else
        nSize = nSize0;
    return nSize;
}
