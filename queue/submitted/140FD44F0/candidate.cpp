// A strided view of rows: the first row, how many rows, and the bytes from one row to the next.
struct Rows_140FD44F0
{
    unsigned char* pData;                   // 0x00
    unsigned int nRows;                     // 0x08
    unsigned int nStride;                   // 0x0C

    Rows_140FD44F0 Slice(unsigned int nFirst, unsigned int nEnd) const
    {
        Rows_140FD44F0 tSlice;
        tSlice.pData = pData + nStride * nFirst;
        tSlice.nRows = nEnd - nFirst;
        tSlice.nStride = nStride;
        return tSlice;
    }
};

struct Worker_140FD44F0
{
    virtual void Slot0();
    virtual bool Run(void* pContext, int nArg1, int nArg2, int nArg3, Rows_140FD44F0* pFirst, Rows_140FD44F0* pSecond, Rows_140FD44F0* pThird);
};

struct Job_140FD44F0
{
    void* p00;                              // 0x00
    void* pContext;                         // 0x08
};

// Runs the worker on rows [nFirst, nEnd) of the three views (the second one only when it has rows); fails without
// a context.
// 0x0000000140FD44F0
bool sub_0000000140FD44F0(Job_140FD44F0* pJob, int nArg1, int nArg2, int nArg3, const Rows_140FD44F0* pFirst, const Rows_140FD44F0* pSecond, const Rows_140FD44F0* pThird, unsigned int nFirst, unsigned int nEnd, Worker_140FD44F0* pWorker)
{
    Rows_140FD44F0 tFirst = pFirst->Slice(nFirst, nEnd);
    Rows_140FD44F0 tSecond = (pSecond->pData && pSecond->nRows) ? pSecond->Slice(nFirst, nEnd) : *pSecond;
    Rows_140FD44F0 tThird = pThird->Slice(nFirst, nEnd);
    if (!pJob->pContext)
        return false;
    return pWorker->Run(pJob->pContext, nArg1, nArg2, nArg3, &tFirst, &tSecond, &tThird);
}
