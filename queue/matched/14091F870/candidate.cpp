// When any of the three timers is still running, advances them and then updates with the given input.
struct Object_000000014091F870
{
    char unk0x000[0x250];
    float fFirst;   // 0x250
    char unk0x254[0x50];
    float fSecond;   // 0x2A4
    char unk0x2A8[0x1C];
    float fThird;   // 0x2C4
};

void sub_000000014091DC30(Object_000000014091F870* pThis);   // 0x000000014091DC30
void sub_000000014091E390(Object_000000014091F870* pThis, void* pInput);   // 0x000000014091E390

// 0x000000014091F870
void sub_000000014091F870(Object_000000014091F870* pThis, void* pInput)
{
    if (pThis->fFirst > 0.0f || pThis->fSecond > 0.0f || pThis->fThird > 0.0f)
    {
        sub_000000014091DC30(pThis);
        sub_000000014091E390(pThis, pInput);
    }
}
