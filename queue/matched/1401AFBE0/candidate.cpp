struct sub_00000001405FC700_Panel;

struct ProgressBar_1401AFCB0;
void sub_00000001401AFCB0(ProgressBar_1401AFCB0* pBar, int nPercent);   // 0x00000001401AFCB0
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* pThis);   // 0x00000001405FC1C0

struct Panel_1401AFBE0
{
    char unk0x00[0x88];
    void* pActiveBuffer;                    // 0x88
    char unk0x90[0x108 - 0x90];
    void* pSource;                          // 0x108
    void* pSourceData;                      // 0x110
    char unk0x118[0x130 - 0x118];
    char aBuffer[0x194 - 0x130];            // 0x130
    int nValue;                             // 0x194
};

// 0x00000001401AFBE0
void sub_00000001401AFBE0(Panel_1401AFBE0* pThis)
{
    sub_00000001401AFCB0((ProgressBar_1401AFCB0*)pThis, pThis->nValue);
    if (pThis->pSourceData)
    {
        sub_00000001405F42B0(pThis->aBuffer, pThis->pSource, 0);
        pThis->pActiveBuffer = pThis->aBuffer;
        sub_00000001405FC1C0((sub_00000001405FC700_Panel*)pThis);
    }
}
