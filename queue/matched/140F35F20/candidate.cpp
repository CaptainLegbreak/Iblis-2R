struct Skinner_140F35F60;
struct Job_140F35F60;
void sub_0000000140F35F60(Skinner_140F35F60* pThis, const Job_140F35F60* pJob, unsigned int nFirst, unsigned int nCount);   // 0x0000000140F35F60

// 0x0000000140F35F20
void sub_0000000140F35F20(void* pUnused, void* pArg1, void* pArg2, int nArg3, int nArg4)
{
    sub_0000000140F35F60((Skinner_140F35F60*)pArg1, (const Job_140F35F60*)pArg2, nArg3, nArg4);
}
