struct sub_000000014066C040_Panel
{
    char aUnk00[0x88];
    void* pActive;                          // 0x88
    char aUnk90[0x108 - 0x90];
    void* pSource;                          // 0x108
    void* pPending;                         // 0x110
    char aUnk118[0x18];
    char aBuffer[1];                        // 0x130
};

void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00

// 0x000000014066C040
void sub_000000014066C040(sub_000000014066C040_Panel* pThis)
{
    if (pThis->pPending)
        sub_0000000140663BF0(pThis->aBuffer, pThis->pSource, nullptr);
    pThis->pActive = pThis->aBuffer;
    sub_000000014066BB00(pThis);
}
