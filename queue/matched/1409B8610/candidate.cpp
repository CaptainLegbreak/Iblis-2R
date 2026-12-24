extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long nMilliseconds,
                                                                             int bAlertable);

class Clock_1409B8610
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual unsigned long long Now();
    virtual void Arm(unsigned long long nDeadline, void* hEvent);
};

struct Timer_1409B8610
{
    void* pVtbl;                            // 0x00
    Clock_1409B8610* pClock;                // 0x08
    void* hEvent;                           // 0x10
    unsigned long long nDeadline;           // 0x18
};

struct Nanoseconds_1409B8610 { long long nCount; };
// 0x00000001409B8610
bool sub_00000001409B8610(void* pThis, Timer_1409B8610* pTimer, Nanoseconds_1409B8610 timeout)
{
    Clock_1409B8610* pClock = pTimer->pClock;
    unsigned long long nNow = pClock->Now();
    unsigned long long nDeadline = pTimer->nDeadline;
    if (nNow < nDeadline)
    {
        pClock->Arm(nDeadline, pTimer->hEvent);
        return WaitForSingleObjectEx(pTimer->hEvent, (unsigned long)(timeout.nCount / 1000000), 0) == 0;
    }
    return true;
}
