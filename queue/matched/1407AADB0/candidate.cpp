struct SockAddr_1407AADB0 { unsigned short nFamily; };

// 0x00000001407AADB0
int sub_00000001407AADB0(const SockAddr_1407AADB0* pAddr)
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
