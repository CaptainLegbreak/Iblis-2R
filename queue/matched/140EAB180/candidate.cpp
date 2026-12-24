struct Skinner_140EAE380;
struct Job_140EAE380;
void sub_0000000140EAE380(Skinner_140EAE380* pThis, const Job_140EAE380* pJob, unsigned int nFirst, unsigned int nCount);   // 0x0000000140EAE380

// 0x0000000140EAB180
void sub_0000000140EAB180(void* pUnused, void* pArg1, void* pArg2, int nArg3, int nArg4)
{
    sub_0000000140EAE380((Skinner_140EAE380*)pArg1, (const Job_140EAE380*)pArg2, nArg3, nArg4);
}
