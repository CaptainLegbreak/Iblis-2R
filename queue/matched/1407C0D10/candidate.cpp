// Sends message 0x30C for the given record, then flushes the target; always succeeds.
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
struct Report_140BEA190;
bool sub_0000000140BEA190(Report_140BEA190* pReport, const char* pPath, bool bCopy);   // 0x0000000140BEA190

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
    sub_0000000140BEA190((Report_140BEA190*)(*pJob->ppQueue), (const char*)pJob->pTarget, 1);
    return true;
}
