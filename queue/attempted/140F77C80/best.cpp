struct sub_0000000140F77C80_Stream
{
    const void* pOps;
    unsigned short nA;
    unsigned char padA[2];
    int nB;
    int nC;
    short nD;
    unsigned char pad16[2];
    int nE;
    unsigned char pad1C[0x1C];
    void* apSlots[6];
};

extern const char g_00000001417B1B50[]; // 0x00000001417B1B50
void sub_0000000140F778D0(sub_0000000140F77C80_Stream* pStream); // 0x0000000140F778D0

// 0x0000000140F77C80
sub_0000000140F77C80_Stream* sub_0000000140F77C80(sub_0000000140F77C80_Stream* pStream)
{
    if (pStream)
    {
    sub_0000000140F778D0(pStream);
    pStream->nA = 0;
    pStream->nB = 0;
    pStream->nE = 0;
    pStream->nC = 0;
    pStream->nD = 0;
    pStream->apSlots[0] = nullptr;
    pStream->apSlots[1] = nullptr;
    pStream->apSlots[2] = nullptr;
    pStream->apSlots[3] = nullptr;
    pStream->apSlots[4] = nullptr;
    pStream->apSlots[5] = nullptr;
    pStream->pOps = g_00000001417B1B50;
    return pStream;
    }
    return nullptr;
}
