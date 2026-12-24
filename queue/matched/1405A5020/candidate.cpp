struct Rec_1405A5020 { char pad[0x10]; unsigned int dwPacked; };

// 0x00000001405A5020
unsigned int sub_00000001405A5020(Rec_1405A5020** ppRec)
{
    Rec_1405A5020* pRec = *ppRec;
    if (pRec)
        return pRec->dwPacked & 0x3FFFFFFF;
    return 0;
}
