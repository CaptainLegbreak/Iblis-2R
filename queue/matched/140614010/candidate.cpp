struct Rec_140614010 { char pad[0x10]; unsigned int dwPacked; };

// 0x0000000140614010
unsigned int sub_0000000140614010(Rec_140614010** ppRec)
{
    Rec_140614010* pRec = *ppRec;
    if (pRec)
        return pRec->dwPacked & 0x3FFFFFFF;
    return 0;
}
