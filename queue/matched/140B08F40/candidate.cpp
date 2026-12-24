struct D2Object140B08F40Strc
{
    char pad0x00[0x68];
    int nId;                            // 0x68
};

struct D2Search140B08F40Strc
{
    int nId;                            // 0x00
    D2Object140B08F40Strc* pFound;      // 0x08
};

// 0x0000000140B08F40
int sub_0000000140B08F40(void* pUnused, D2Object140B08F40Strc* pObject, D2Search140B08F40Strc* pSearch)
{
    if (pObject->nId == pSearch->nId)
    {
        pSearch->pFound = pObject;
        return 1;
    }

    return 0;
}
