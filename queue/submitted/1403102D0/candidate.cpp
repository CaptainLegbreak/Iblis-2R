struct Unit_1403102D0
{
    int nType;          // 0x00
    char pad4[0xC - 4];
    int nClass;         // 0x0C
    char pad10[0x124 - 0x10];
    unsigned int dwFlags;     // 0x124
    unsigned int dwFlagsEx;   // 0x128
};

// 0x00000001403102D0
void sub_00000001403102D0(void* pGame, Unit_1403102D0* pUnit, int* pCount)
{
    if (!pUnit || (pUnit->dwFlags & 0x10000))
        return;

    switch (pUnit->nType)
    {
    case 0:
        if (!pUnit->nClass || pUnit->nClass == 0x11)
            return;
        break;
    case 1:
        if (!pUnit->nClass)
            return;
        if (pUnit->nClass == 0xC)
            return;
        break;
    default:
        if (pUnit->dwFlagsEx & 0x4000000)
            return;
        break;
    }
    ++*pCount;
}
