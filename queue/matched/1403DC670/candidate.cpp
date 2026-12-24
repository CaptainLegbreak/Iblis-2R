struct D2Object1403DC670Strc
{
    char pad0x00[0x0C];
    int nType;                          // 0x0C
};

void sub_00000001403DC360(void* p1, D2Object1403DC670Strc* pObject, void* p3, int nCount);   // 0x00000001403DC360

// 0x00000001403DC670
void sub_00000001403DC670(void* p1, D2Object1403DC670Strc* pObject, void* p3, int nCount)
{
    if (nCount && (!pObject || pObject->nType != 3))
    {
        sub_00000001403DC360(p1, pObject, p3, nCount);
    }
}
