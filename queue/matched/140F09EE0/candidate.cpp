struct D2Local_140F09EE0
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

void sub_0000000140F0A190(D2Local_140F09EE0* pThis);   // 0x0000000140F0A190
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140F09EE0
bool sub_0000000140F09EE0(D2Local_140F09EE0* pThis)
{
    pThis->nFlags &= ~8;
    sub_0000000140F0A190(pThis);
    return true;
}
