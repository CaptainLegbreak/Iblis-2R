// Runs 0x141223ED0 with a result-collecting callback object (vtable 0x141E9AFD8) and returns what it collected. Written
// from the disassembly.

struct sub_0000000141225C60_Callback
{
    const void* pVtable;                             // +0x00
    unsigned long long nResult;                      // +0x08
};

extern const void* const g_0000000141E9AFD8;   // 0x0000000141E9AFD8
void sub_0000000141223ED0(void* pArg1, void* pArg2, void* pArg3, sub_0000000141225C60_Callback* pCallback);   // 0x0000000141223ED0

// 0x0000000141225C60
int sub_0000000141225C60(void* pArg1, void* pArg2)
{
    sub_0000000141225C60_Callback tCallback;
    tCallback.pVtable = &g_0000000141E9AFD8;
    tCallback.nResult = 0;
    sub_0000000141223ED0(pArg1, pArg2, nullptr, &tCallback);
    return (int)tCallback.nResult;
}
