struct D2Object140B82EB0Strc
{
    char pad0x00[0x68];
    int nId;                            // 0x68
};

struct D2Search140B82EB0Strc
{
    int nId;                            // 0x00
    D2Object140B82EB0Strc* pFound;      // 0x08
};

// 0x0000000140B82EB0
int sub_0000000140B82EB0(void* pUnused, D2Object140B82EB0Strc* pObject, D2Search140B82EB0Strc* pSearch)
{
    if (pObject->nId == pSearch->nId)
    {
        pSearch->pFound = pObject;
        return 1;
    }

    return 0;
}
