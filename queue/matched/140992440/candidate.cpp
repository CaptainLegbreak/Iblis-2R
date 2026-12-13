// When any of the three timers is still running, advances them and then updates with the given input.
struct Object_0000000140992440
{
    char unk0x000[0x250];
    float fFirst;   // 0x250
    char unk0x254[0x50];
    float fSecond;   // 0x2A4
    char unk0x2A8[0x1C];
    float fThird;   // 0x2C4
};

void sub_0000000140990800(Object_0000000140992440* pThis);   // 0x0000000140990800
void sub_0000000140990F60(Object_0000000140992440* pThis, void* pInput);   // 0x0000000140990F60

// 0x0000000140992440
void sub_0000000140992440(Object_0000000140992440* pThis, void* pInput)
{
    if (pThis->fFirst > 0.0f || pThis->fSecond > 0.0f || pThis->fThird > 0.0f)
    {
        sub_0000000140990800(pThis);
        sub_0000000140990F60(pThis, pInput);
    }
}
