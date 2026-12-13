struct sub_00000001406BC220_Panel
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
void sub_00000001406BC270(sub_00000001406BC220_Panel* pThis);   // 0x00000001406BC270

// 0x00000001406BC220
void sub_00000001406BC220(sub_00000001406BC220_Panel* pThis)
{
    if (pThis->pPending)
        sub_0000000140663BF0(pThis->aBuffer, pThis->pSource, nullptr);
    pThis->pActive = pThis->aBuffer;
    sub_00000001406BC270(pThis);
}
