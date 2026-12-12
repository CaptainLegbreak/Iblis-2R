// Sends message 0x30C for the given record, then flushes the target; always succeeds.
void sub_0000000140BC6E70(char* pTarget, int nMessage, char const* pContext, char const* pData);   // 0x0000000140BC6E70
void sub_0000000140BEA190(void* pQueue, void* pTarget, char bFlush);   // 0x0000000140BEA190

struct sub_00000001407C0D10_Job
{
    void* unk0x00;     // +0x00
    char* pTarget;     // +0x08
    const char** ppContext;  // +0x10
    void** ppQueue;    // +0x18
};

// 0x00000001407C0D10
bool sub_00000001407C0D10(sub_00000001407C0D10_Job* pJob, char* pRecord)
{
    sub_0000000140BC6E70(pJob->pTarget, 0x30C, *pJob->ppContext, pRecord + 0xC);
    sub_0000000140BEA190(*pJob->ppQueue, pJob->pTarget, 1);
    return true;
}
