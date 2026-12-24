// The worker's thread: runs every queued job, signalling the producer after each, then sleeps until more arrive or it
// is told to stop.
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

struct Job_1409ACB50
{
    char aData[0x20];
};

struct Event_1409ACB50
{
    void* hEvent;                           // 0x00

    __forceinline unsigned long Set() { return SetEvent(hEvent) ? 0 : GetLastError(); }
    __forceinline unsigned long Reset() { return ResetEvent(hEvent) ? 0 : GetLastError(); }
    __forceinline void Wait() { WaitForSingleObject(hEvent, 0xFFFFFFFF); }
};

struct Worker_1409ACB50
{
    unsigned long long nCapacity;           // 0x00
    Job_1409ACB50* aJobs;                   // 0x08
    Event_1409ACB50 tWork;                  // 0x10
    char pad18[0x30];
    volatile bool bStop;                    // 0x48
    volatile unsigned long long nRead;      // 0x50
    volatile unsigned long long nWrite;     // 0x58
    char pad60[0x58];
    Event_1409ACB50 tDone;                  // 0xB8

    __forceinline Job_1409ACB50* At(unsigned long long n) { return &aJobs[n % nCapacity]; }
    __forceinline Job_1409ACB50* Pop()
    {
        if (nRead == nWrite)
            return nullptr;
        unsigned long long nIndex = nRead % nCapacity;
        Job_1409ACB50* pJob = aJobs + nIndex;
        nRead = nRead + 1;
        return pJob;
    }
    void Run(Job_1409ACB50* pJob);           // 0x00000001409ACC20
};

// 0x00000001409ACB50
unsigned long sub_00000001409ACB50(Worker_1409ACB50* pWorker)
{
    do
    {
        Job_1409ACB50* pJob = pWorker->Pop();
        while (pJob)
        {
            pWorker->Run(pJob);
            pWorker->tDone.Set();
            pJob = pWorker->Pop();
        }
        pWorker->tWork.Wait();
        pWorker->tWork.Reset();
    } while (!pWorker->bStop);
    return 0;
}
