// Timer reset: converts the current performance counter (0x140A575F0, 0x14122C280) and stores it as the start,
// last, previous and current times. Written from the disassembly.

struct sub_0000000141445860_Timer
{
    char _unk0x00[0x8];
    unsigned long long nStart;                       // +0x08
    char _unk0x10[0x10];
    unsigned long long nLast;                        // +0x20
    unsigned long long nPrevious;                    // +0x28
    unsigned long long nCurrent;                     // +0x30
};

long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280

// 0x0000000141445860
void sub_0000000141445860(sub_0000000141445860_Timer* pTimer)
{
    const unsigned long long nNow = sub_000000014122C280(sub_0000000140A575F0());
    pTimer->nStart = nNow;
    pTimer->nLast = nNow;
    pTimer->nPrevious = nNow;
    pTimer->nCurrent = nNow;
}
