// Source by chat 2r-7a4c (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

#pragma pack(push, 2)
struct Run_140AF3F00
{
    unsigned long long nId;                 // 0x00
    unsigned char nType;                    // 0x08
    char pad09[9];

};
#pragma pack(pop)

struct Slot_140AF3F00
{
    int nUsed;                              // 0x00
    char pad04[0x12];
    unsigned char nKind;                    // 0x16
    char pad17;
};

struct Page_140AF3F00
{
    Slot_140AF3F00 aSlots[21];              // 0x000
    char pad1F8[8];
};

struct Worker_140AF3F00
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50
    char pad54[4];
    Run_140AF3F00* pRuns;                   // 0x58
    unsigned int nRuns;                     // 0x60
    char pad64[4];
    Page_140AF3F00* pPages;                 // 0x68
    unsigned int nPages;                    // 0x70
};

void sub_0000000140AF9F00(int nAttempts, void* pTask);   // 0x0000000140AF9F00
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140AF9F40(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140AF9F40

// Counts the worker's distinct runs, then adjusts the count by the kinds of the used slots on its pages (stopping at
// the first unused one); a fault is reported to the filter, which decides whether to wait half a second and count again.
// 0x0000000140AF3F00
int sub_0000000140AF3F00(Worker_140AF3F00* pWorker)
{
    int nAttempts = 0;
    int nResult;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            int nCount = 0;
            if (pWorker->nRuns)
            {
                Run_140AF3F00* pPrev = pWorker->pRuns;
                nCount = 1;
                for (unsigned int i = 1; i < pWorker->nRuns; ++i)
                {
                    Run_140AF3F00* pRun = &pWorker->pRuns[i];
                    unsigned long long nId = pRun->nId;
                    unsigned char nType;
                    if (nId != pPrev->nId || (nType = pRun->nType) != pPrev->nType)
                    {
                        ++nCount;
                        pPrev = pRun;
                    }
                }
            }
            if (pWorker->nPages)
            {
                Page_140AF3F00* pPages = pWorker->pPages;
                bool bEnd = false;
                for (unsigned int j = 0; j < pWorker->nPages; ++j)
                {
                    Page_140AF3F00* pPage = &pPages[j];
                    for (unsigned int k = 0; k < 21; ++k)
                    {
                        if (pPage->aSlots[k].nUsed == 0)
                        {
                            bEnd = true;
                            break;
                        }
                        unsigned char nKind = pPage->aSlots[k].nKind;
                        if (nKind == 1 || nKind == 2)
                            ++nCount;
                        else if (nKind == 3)
                            --nCount;
                    }
                    if (bEnd)
                        break;
                }
            }
            nResult = nCount;
            sub_0000000140AF9F00(nAttempts, pWorker->pTask);
            break;
        }
        __except (pInfo = (_EXCEPTION_POINTERS*)_exception_info(),
                  sub_0000000140AF9F40(pInfo, pWorker->pOwner, pWorker->nKind, ++nAttempts, pWorker->pTask))
        {
            Sleep(500);
        }
    }

    return nResult;
}
