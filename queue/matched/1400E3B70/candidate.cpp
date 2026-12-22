// 0x00000001400E3B70  for each of 15 modes a monster class allows, set the mode up for that class
struct Record_14006CAE0;
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct Linked_14006CB50
{
    char unknown[0xF0];
    unsigned char aModeBits[16];    // 0xF0
};
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
extern const int g_0000000141607720[15];   // 0x0000000141607720
extern const int g_dwBitMasks[];   // 0x000000014165ABB0
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct ModeParams_1400E3B70
{
    unsigned short nClass;          // 0x00
    char pad02[0x32];
};

void sub_00000001400E3800(unsigned char nVersion, Record_14006CAE0* pRecord, int nMode, ModeParams_1400E3B70* pParams, int bForce);   // 0x00000001400E3800

// 0x00000001400E3B70
void sub_00000001400E3B70(unsigned char nVersion, int nClass, int bForce)
{
    Record_14006CAE0* pRecord = sub_000000014006CAE0(nVersion, nClass);
    if (!pRecord)
        return;
    Linked_14006CB50* pModes = sub_000000014006CB50(nVersion, nClass);
    if (!pModes)
        return;
    int bFlag = bForce;
    for (int i = 0; i < 15; ++i)
    {
        int nMode = g_0000000141607720[i];
        if (pModes->aModeBits[nMode >> 3] & g_dwBitMasks[nMode & 7])
        {
            if (bFlag || !(1.0f > g_0000000141EDE590))
                bFlag = 1;
            ModeParams_1400E3B70 tParams = {};
            tParams.nClass = (unsigned short)nClass;
            sub_00000001400E3800(nVersion, pRecord, nMode, &tParams, bFlag);
        }
    }
}
