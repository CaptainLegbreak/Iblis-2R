struct sub_000000014066C040_Panel;

struct ProgressBar_1401F23D0;
void sub_00000001401F23D0(ProgressBar_1401F23D0* pBar, int nPercent);   // 0x00000001401F23D0
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00

struct Panel_1401F2300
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

// 0x00000001401F2300
void sub_00000001401F2300(Panel_1401F2300* pThis)
{
    sub_00000001401F23D0((ProgressBar_1401F23D0*)pThis, pThis->nValue);
    if (pThis->pSourceData)
    {
        sub_0000000140663BF0(pThis->aBuffer, pThis->pSource, 0);
        pThis->pActiveBuffer = pThis->aBuffer;
        sub_000000014066BB00((sub_000000014066C040_Panel*)pThis);
    }
}
