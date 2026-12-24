__declspec(noalias) void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
__declspec(noalias) bool sub_000000014015A520(int nId, bool bFlag, unsigned short nKey, void** ppResult);   // 0x000000014015A520

struct Panel_140D088D0
{
    char aUnk000[0x170];
    int nSoundId;                    // 0x170
    char aUnk174[0x1C];
    bool bFlag;                      // 0x190
    char aUnk191[3];
    int nId;                         // 0x194
    char aUnk198[0x12];
    bool bEmpty;                     // 0x1AA
};

__declspec(noalias) void sub_0000000140D08950(Panel_140D088D0* pThis, void* pResult);   // 0x0000000140D08950

// Looks the key up; on success switches the panel to id 0x45, plays its sound and marks it empty when nothing came
// back, then hands the result on.
// 0x0000000140D088D0
void sub_0000000140D088D0(Panel_140D088D0* pThis, unsigned short nKey)
{
    void* pResult;
if (sub_000000014015A520(pThis->nId, pThis->bFlag, nKey, &pResult))
    {
        pThis->nId = 0x45;
        sub_000000014010F530(pThis->nSoundId, nullptr, nullptr, nullptr, false);
        if (!pResult)
            pThis->bEmpty = true;
    }
    sub_0000000140D08950(pThis, pResult);
    pResult = 0;
}
