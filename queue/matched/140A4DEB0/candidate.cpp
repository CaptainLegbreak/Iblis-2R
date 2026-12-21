// Posts a type-3 event carrying this object's id to its queue when the queue runs a worker thread; otherwise runs
// the queue's handler directly under its lock. Returns an empty result.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct EventQueue_140A4DEB0;
class Source_140A4DEB0;
struct Event_140A4DEB0;
void sub_0000000140A46700(EventQueue_140A4DEB0* pQueue, unsigned char nType, int nId, Source_140A4DEB0* pSource, Event_140A4DEB0* pEvent);   // 0x0000000140A46700
// iblis: differs takes the event by pointer as 0x140A4DE10 does; the definition's Payload type holds an array, which would add a stack cookie here that the original lacks
void sub_0000000140A43EE0(EventQueue_140A4DEB0* pQueue);   // 0x0000000140A43EE0
struct EventQueue_140A4DEB0
{
    char aUnk00[0x30];
    void* pLock;                    // 0x30 SRWLOCK
    char aUnk38[0x4D8 - 0x38];
    bool bThreaded;                 // 0x4D8
    char aUnk4D9[0x510 - 0x4D9];
    int nSerial;                    // 0x510
};
struct Event_140A4DEB0
{
    int nSerial;                            // 0x00
    int n04;                                // 0x04
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    unsigned long long n38;                 // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long n48;                 // 0x48
    unsigned long long n50;                 // 0x50
};
struct Result_140A4DEB0
{
    bool bFailed;
    bool bRetry;
    int nValue;
};
class Source_140A4DEB0
{
public:
    Result_140A4DEB0 sub_0000000140A4DEB0();
private:
    char aUnk00[0x38];
    int nId;                                // 0x38
    EventQueue_140A4DEB0* pQueue;           // 0x40
};
// 0x0000000140A4DEB0
Result_140A4DEB0 Source_140A4DEB0::sub_0000000140A4DEB0()
{
    EventQueue_140A4DEB0* pEvents = pQueue;
    if (pEvents->bThreaded)
    {
        int nSourceId = nId;
        Event_140A4DEB0 tEvent = {};
        tEvent.nSerial = ++pEvents->nSerial;
        sub_0000000140A46700(pEvents, 3, nSourceId, this, &tEvent);
    }
    else
    {
        AcquireSRWLockExclusive(&pEvents->pLock);
        sub_0000000140A43EE0(pQueue);
        ReleaseSRWLockExclusive(&pEvents->pLock);
    }
    Result_140A4DEB0 tResult;
    tResult.bFailed = false;
    tResult.bRetry = false;
    tResult.nValue = 0;
    return tResult;
}
