struct ExceptionRecord_140B58AC0
{
    unsigned int nCode;                 // 0x00
    unsigned int nFlags;                // 0x04
    void* pRecord;                      // 0x08
    void* pAddress;                     // 0x10
    unsigned int nParameters;           // 0x18
    unsigned long long aInfo[15];       // 0x20
};

struct Report_140B58AC0
{
    char aHeader[0x10];
    ExceptionRecord_140B58AC0 tRecord;  // 0x10
    char aRest[0x580 - 0x10 - sizeof(ExceptionRecord_140B58AC0)];
};

void sub_0000000140B580C0(Report_140B58AC0* pReport);   // 0x0000000140B580C0
int sub_0000000140B58220(int nKind, void* pFirst, int nMinusFour, int nOne, void* pSecond, bool bFlag, int nOne2, Report_140B58AC0* pReport);   // 0x0000000140B58220

// Builds a report; for an assertion failure (0xC0000420) with both pointers it records them as three parameters, then submits it.
// 0x0000000140B58AC0
int sub_0000000140B58AC0(int nKind, void* pFirst, void* pUnused, void* pSecond)
{
    Report_140B58AC0 tReport;
    sub_0000000140B580C0(&tReport);
    if (pSecond && pFirst && tReport.tRecord.nCode == 0xC0000420)
    {
        tReport.tRecord.nParameters = 3;
        tReport.tRecord.aInfo[0] = (unsigned long long)pSecond;
        tReport.tRecord.aInfo[1] = (unsigned long long)pFirst;
        tReport.tRecord.aInfo[2] = (unsigned long long)-4;
    }
    else
    {
        tReport.tRecord.nParameters = 0;
    }
    return sub_0000000140B58220(nKind, pFirst, -4, 1, pSecond, false, 1, &tReport);
}
