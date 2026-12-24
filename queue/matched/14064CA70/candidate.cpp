struct sub_000000014064CA70_Panel
{
    char aUnk00[0x88];
    void* pActive;                          // 0x88
    char aUnk90[0x108 - 0x90];
    void* pSource;                          // 0x108
    void* pPending;                         // 0x110
    char aUnk118[0x18];
    char aBuffer[1];                        // 0x130
};

void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
void sub_000000014064CAC0(sub_000000014064CA70_Panel* pThis);   // 0x000000014064CAC0

// 0x000000014064CA70
void sub_000000014064CA70(sub_000000014064CA70_Panel* pThis)
{
    if (pThis->pPending)
        sub_00000001405F42B0(pThis->aBuffer, pThis->pSource, nullptr);
    pThis->pActive = pThis->aBuffer;
    sub_000000014064CAC0(pThis);
}
