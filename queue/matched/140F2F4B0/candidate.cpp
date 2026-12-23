struct Skinner_140F326B0;
struct Job_140F326B0;
void sub_0000000140F326B0(Skinner_140F326B0* pThis, const Job_140F326B0* pJob, unsigned int nFirst, unsigned int nCount);   // 0x0000000140F326B0

// 0x0000000140F2F4B0
void sub_0000000140F2F4B0(void* pUnused, void* pArg1, void* pArg2, int nArg3, int nArg4)
{
    sub_0000000140F326B0((Skinner_140F326B0*)pArg1, (const Job_140F326B0*)pArg2, nArg3, nArg4);
}
