// The worker's thread: runs every queued job, signalling the producer after each, then sleeps until more arrive or it
// is told to stop.
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

struct Job_140A1F760
{
    char aData[0x20];
};

struct Event_140A1F760
{
    void* hEvent;                           // 0x00

    __forceinline unsigned long Set() { return SetEvent(hEvent) ? 0 : GetLastError(); }
    __forceinline unsigned long Reset() { return ResetEvent(hEvent) ? 0 : GetLastError(); }
    __forceinline void Wait() { WaitForSingleObject(hEvent, 0xFFFFFFFF); }
};

struct Worker_140A1F760
{
    unsigned long long nCapacity;           // 0x00
    Job_140A1F760* aJobs;                   // 0x08
    Event_140A1F760 tWork;                  // 0x10
    char pad18[0x30];
    volatile bool bStop;                    // 0x48
    volatile unsigned long long nRead;      // 0x50
    volatile unsigned long long nWrite;     // 0x58
    char pad60[0x58];
    Event_140A1F760 tDone;                  // 0xB8

    __forceinline Job_140A1F760* At(unsigned long long n) { return &aJobs[n % nCapacity]; }
    __forceinline Job_140A1F760* Pop()
    {
        if (nRead == nWrite)
            return nullptr;
        unsigned long long nIndex = nRead % nCapacity;
        Job_140A1F760* pJob = aJobs + nIndex;
        nRead = nRead + 1;
        return pJob;
    }
    void Run(Job_140A1F760* pJob);           // 0x0000000140A1F830
};

// 0x0000000140A1F760
unsigned long sub_0000000140A1F760(Worker_140A1F760* pWorker)
{
    do
    {
        Job_140A1F760* pJob = pWorker->Pop();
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
