extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long nMilliseconds,
                                                                             int bAlertable);

class Clock_140A2B220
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

struct Timer_140A2B220
{
    void* pVtbl;                            // 0x00
    Clock_140A2B220* pClock;                // 0x08
    void* hEvent;                           // 0x10
    unsigned long long nDeadline;           // 0x18
};

struct Nanoseconds_140A2B220 { long long nCount; };
// 0x0000000140A2B220
bool sub_0000000140A2B220(void* pThis, Timer_140A2B220* pTimer, Nanoseconds_140A2B220 timeout)
{
    Clock_140A2B220* pClock = pTimer->pClock;
    unsigned long long nNow = pClock->Now();
    unsigned long long nDeadline = pTimer->nDeadline;
    if (nNow < nDeadline)
    {
        pClock->Arm(nDeadline, pTimer->hEvent);
        return WaitForSingleObjectEx(pTimer->hEvent, (unsigned long)(timeout.nCount / 1000000), 0) == 0;
    }
    return true;
}
