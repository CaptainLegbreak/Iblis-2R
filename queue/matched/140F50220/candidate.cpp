// A strided view of rows: the first row, how many rows, and the bytes from one row to the next.
struct Rows_140F50220
{
    unsigned char* pData;                   // 0x00
    unsigned int nRows;                     // 0x08
    unsigned int nStride;                   // 0x0C

    Rows_140F50220 Slice(unsigned int nFirst, unsigned int nEnd) const
    {
        Rows_140F50220 tSlice;
        tSlice.pData = pData + nStride * nFirst;
        tSlice.nRows = nEnd - nFirst;
        tSlice.nStride = nStride;
        return tSlice;
    }
};

struct Worker_140F50220
{
    virtual void Slot0();
    virtual bool Run(void* pContext, int nArg1, int nArg2, int nArg3, Rows_140F50220* pFirst, Rows_140F50220* pSecond, Rows_140F50220* pThird);
};

struct Job_140F50220
{
    void* p00;                              // 0x00
    void* pContext;                         // 0x08
};

// Runs the worker on rows [nFirst, nEnd) of the three views (the second one only when it has rows); fails without
// a context.
// 0x0000000140F50220
bool sub_0000000140F50220(Job_140F50220* pJob, int nArg1, int nArg2, int nArg3, const Rows_140F50220* pFirst, const Rows_140F50220* pSecond, const Rows_140F50220* pThird, unsigned int nFirst, unsigned int nEnd, Worker_140F50220* pWorker)
{
    Rows_140F50220 tFirst = pFirst->Slice(nFirst, nEnd);
    Rows_140F50220 tSecond = (pSecond->pData && pSecond->nRows) ? pSecond->Slice(nFirst, nEnd) : *pSecond;
    Rows_140F50220 tThird = pThird->Slice(nFirst, nEnd);
    if (!pJob->pContext)
        return false;
    return pWorker->Run(pJob->pContext, nArg1, nArg2, nArg3, &tFirst, &tSecond, &tThird);
}
