struct Unk140577DE0
{
    char unk0x00[0x38];
    unsigned short* pIndices;               // 0x38
};

// 0x0000000140577DE0
void sub_0000000140577DE0(Unk140577DE0* pThis, __int64 nFirst, __int64 nSecond)
{
    unsigned short* pIndices = pThis->pIndices;
    const unsigned short nTemp = pIndices[nSecond];
    pIndices[nSecond] = pIndices[nFirst];
    pIndices[nFirst] = nTemp;
}
