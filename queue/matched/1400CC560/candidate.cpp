// 0x00000001400CC560  for each of 15 modes a monster class allows, set the mode up for that class
struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
struct Linked_140067150
{
    char unknown[0xF0];
    unsigned char aModeBits[16];    // 0xF0
};
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
extern const int g_00000001415698A8[15];   // 0x00000001415698A8
extern int g_dwBitMasks[];   // 0x0000000141578EC0
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct ModeParams_1400CC560
{
    unsigned short nClass;          // 0x00
    char pad02[0x32];
};

void sub_00000001400CC1F0(unsigned char nVersion, Record_1400670E0* pRecord, int nMode, ModeParams_1400CC560* pParams, int bForce);   // 0x00000001400CC1F0

// 0x00000001400CC560
void sub_00000001400CC560(unsigned char nVersion, int nClass, int bForce)
{
    Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, nClass);
    if (!pRecord)
        return;
    Linked_140067150* pModes = sub_0000000140067150(nVersion, nClass);
    if (!pModes)
        return;
    int bFlag = bForce;
    for (int i = 0; i < 15; ++i)
    {
        int nMode = g_00000001415698A8[i];
        if (pModes->aModeBits[nMode >> 3] & g_dwBitMasks[nMode & 7])
        {
            if (bFlag || !(1.0f > g_0000000141DEF328))
                bFlag = 1;
            ModeParams_1400CC560 tParams = {};
            tParams.nClass = (unsigned short)nClass;
            sub_00000001400CC1F0(nVersion, pRecord, nMode, &tParams, bFlag);
        }
    }
}
