struct D2Ring1404AA450Strc
{
    char* pRead;                        // 0x00
    char* pWrite;                       // 0x08
};

// Returns how many bytes the ring buffer holds.
// 0x00000001404AA450
long long sub_00000001404AA450(D2Ring1404AA450Strc* pRing)
{
    char* pWrite = pRing->pWrite;
    if (pWrite < pRing->pRead)
    {
        pWrite += 0x201;
    }
    return pWrite - pRing->pRead;
}
