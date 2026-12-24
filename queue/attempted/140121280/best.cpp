void sub_0000000140120D50(void* pData, unsigned int nSize);   // 0x0000000140120D50
// 0x0000000140121280
void sub_0000000140121280(unsigned char nFlag, unsigned int nValue, unsigned char nMode, unsigned char nExtra, unsigned int nA, unsigned int nB, unsigned char nC, unsigned char nD, unsigned int nE, unsigned int* pIds, unsigned char* pFirst, unsigned char* pSecond)
{
#pragma pack(push, 1)
    struct { unsigned char nType; unsigned char nFlag; unsigned short nZero; unsigned int nB; unsigned char nC; unsigned char nD; unsigned char nE0; unsigned char nE2; unsigned int nValue; unsigned char nMode; unsigned char nExtra; unsigned char nA0; unsigned char nA2;
             unsigned int aIds0; unsigned char a0; unsigned char b0; unsigned int aIds1; unsigned char a1; unsigned char b1; unsigned int aIds2; unsigned char a2; unsigned char b2; } tPacket;
#pragma pack(pop)
    tPacket = {};
    tPacket.nType = 0x26; tPacket.nFlag = nFlag; tPacket.nB = nB; tPacket.nC = nC; tPacket.nD = nD;
    tPacket.nE0 = (unsigned char)nE; tPacket.nE2 = (unsigned char)(nE >> 16); tPacket.nValue = nValue;
    tPacket.nMode = nMode; tPacket.nExtra = nExtra; tPacket.nA0 = (unsigned char)nA; tPacket.nA2 = (unsigned char)(nA >> 16);
    tPacket.aIds0 = tPacket.aIds1 = tPacket.aIds2 = 0xFFFFFFFF;
    if (nFlag && nMode == 2)
    {
        tPacket.aIds0 = pIds[0]; tPacket.a0 = pFirst[0]; tPacket.b0 = pSecond[0];
        tPacket.aIds1 = pIds[1]; tPacket.a1 = pFirst[4]; tPacket.b1 = pSecond[4];
        tPacket.aIds2 = pIds[2]; tPacket.a2 = pFirst[8]; tPacket.b2 = pSecond[8];
    }
    sub_0000000140120D50(&tPacket, 0x24);
}
