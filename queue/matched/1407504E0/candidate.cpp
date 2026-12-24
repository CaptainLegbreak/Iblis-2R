// Sends message 0x30C for the given record, then flushes the target; always succeeds.
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
struct Report_140B6F5A0;
bool sub_0000000140B6F5A0(Report_140B6F5A0* pReport, const char* pPath, bool bCopy);   // 0x0000000140B6F5A0

struct sub_00000001407504E0_Job
{
    void* unk0x00;     // +0x00
    char* pTarget;     // +0x08
    const char** ppContext;  // +0x10
    void** ppQueue;    // +0x18
};

// 0x00000001407504E0
bool sub_00000001407504E0(sub_00000001407504E0_Job* pJob, char* pRecord)
{
    sub_0000000140B4CA00(pJob->pTarget, 0x30C, *pJob->ppContext, pRecord + 0xC);
    sub_0000000140B6F5A0((Report_140B6F5A0*)(*pJob->ppQueue), (const char*)pJob->pTarget, 1);
    return true;
}
