// The ratio of the current value (+0x70 of the info, its second half in mode 2, zero when +0x52 is set)
// to the total from 0x1406AFFA0, as a positive float.
struct Pair_1406B1C80
{
    int nFirst;
    int nSecond;
    long long n08;
};

struct Info_1406B1C80
{
    char _unk0x00[0x52];
    bool bEmpty;                            // 0x52
    char _unk0x53[0x1D];
    Pair_1406B1C80 tValue;                  // 0x70
};

struct Panel_1406B1C80
{
    char _unk0x00[0xD8];
    Info_1406B1C80* pInfo;                  // 0xD8
    int nMode;                              // 0xE0
};

int sub_00000001406AFFA0(Panel_1406B1C80* pPanel);   // 0x00000001406AFFA0
extern "C" float __cdecl fabsf(float);
#pragma intrinsic(fabsf)

// 0x00000001406B1C80
float sub_00000001406B1C80(Panel_1406B1C80* pPanel)
{
    Info_1406B1C80* pInfo = pPanel->pInfo;
    int nValue;
    if (pPanel->nMode == 2)
    {
        Pair_1406B1C80 tValue;
        if (pInfo->bEmpty)
        {
            tValue.nFirst = 0;
            tValue.nSecond = 0;
            tValue.n08 = 0;
        }
        else
            tValue = pInfo->tValue;
        nValue = tValue.nSecond;
    }
    else
        nValue = pInfo->bEmpty ? 0 : pInfo->tValue.nFirst;
    float fValue = (float)nValue;
    return fabsf(fValue / (float)sub_00000001406AFFA0(pPanel));
}
