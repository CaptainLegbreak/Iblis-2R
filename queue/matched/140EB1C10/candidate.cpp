struct Skinner_140EB1FA0;
struct Job_140EB1FA0;
void sub_0000000140EB1FA0(Skinner_140EB1FA0* pThis, const Job_140EB1FA0* pJob, unsigned int nFirst, unsigned int nCount);   // 0x0000000140EB1FA0

// 0x0000000140EB1C10
void sub_0000000140EB1C10(void* pUnused, void* pArg1, void* pArg2, int nArg3, int nArg4)
{
    sub_0000000140EB1FA0((Skinner_140EB1FA0*)pArg1, (const Job_140EB1FA0*)pArg2, nArg3, nArg4);
}
