struct D2Child1403E6EA0Strc
{
    char pad0x00[0x0C];
    int nType;                          // 0x0C
};

struct D2Object1403E6EA0Strc
{
    void* p0;                           // 0x00
    D2Child1403E6EA0Strc* pChild;       // 0x08
};

int sub_00000001403E6BC0(D2Object1403E6EA0Strc* pObject);   // 0x00000001403E6BC0

// 0x00000001403E6EA0
int sub_00000001403E6EA0(D2Object1403E6EA0Strc* pObject)
{
    if (pObject->pChild && pObject->pChild->nType == 2)
    {
        return sub_00000001403E6BC0(pObject);
    }

    return 0;
}
