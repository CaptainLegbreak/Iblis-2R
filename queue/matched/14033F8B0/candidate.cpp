struct D2Object14033F8B0Strc
{
    int n0;                             // 0x00
    int nType;                          // 0x04
};

// 0x000000014033F8B0
bool sub_000000014033F8B0(D2Object14033F8B0Strc* pObject)
{
    if (pObject && (pObject->nType == 4 || pObject->nType == 5))
    {
        return true;
    }

    return false;
}
