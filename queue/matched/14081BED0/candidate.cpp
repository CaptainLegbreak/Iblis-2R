struct SockAddr_14081BED0 { unsigned short nFamily; };

// 0x000000014081BED0
int sub_000000014081BED0(const SockAddr_14081BED0* pAddr)
{
    if (pAddr)
    {
        if (pAddr->nFamily == 23)
            return 28;
        if (pAddr->nFamily == 2)
            return 16;
    }
    return 0;
}
