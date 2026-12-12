struct D2Ring140518700Strc
{
    char* pRead;                        // 0x00
    char* pWrite;                       // 0x08
};

// Returns how many bytes the ring buffer holds.
// 0x0000000140518700
long long sub_0000000140518700(D2Ring140518700Strc* pRing)
{
    char* pWrite = pRing->pWrite;
    if (pWrite < pRing->pRead)
    {
        pWrite += 0x201;
    }
    return pWrite - pRing->pRead;
}
