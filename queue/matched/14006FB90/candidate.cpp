// 0x000000014006FB90  pick the value of the last schedule entry already reached (entries are minutes before an end
// time) and hand it on; the first entry not yet reached sets the next change time
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Step_14006FB90
{
    int nMinutes;   // 0x00
    int nValue;     // 0x04
};

// The engine's vector: the capacity's top bit is set while it does not own its data.
struct Steps_14006FB90
{
    Step_14006FB90* pData;          // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    ~Steps_14006FB90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct OptionalSteps_14006FB90
{
    alignas(8) char aStorage[sizeof(Steps_14006FB90)];  // 0x00
    bool bHasValue;                                     // 0x18

    Steps_14006FB90& Value() { return *reinterpret_cast<Steps_14006FB90*>(aStorage); }
    ~OptionalSteps_14006FB90()
    {
        if (bHasValue)
            Value().~Steps_14006FB90();
    }
};

void sub_000000014027B330(OptionalSteps_14006FB90* pResult); // 0x000000014027B330

struct Registry_140B8B7B0
{
    char pad[0x50B340];
    char tValue[1];     // 0x50B5F0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140BAD9C0(void* pTarget, int nValue, bool bFlag); // 0x0000000140BAD9C0

// When the schedule next changes, if it does.
struct OptionalTime_14006FB90
{
    long long nValue;   // 0x00
    bool bHasValue;     // 0x08

    void Reset() { bHasValue = false; }
    void Assign(long long nNew)
    {
        if (bHasValue)
            nValue = nNew;
        else
        {
            nValue = nNew;
            bHasValue = true;
        }
    }
};
extern OptionalTime_14006FB90 g_0000000141D22200; // 0x0000000141D22200
extern long long g_0000000141D22438; // 0x0000000141D22438
extern bool g_0000000141D22440; // 0x0000000141D22440

// 0x000000014006FB90
void sub_000000014006FB90(const long long* pNow, bool bFlag)
{
    g_0000000141D22200.Reset();
    int nValue = 0;
    OptionalSteps_14006FB90 tSteps;
    sub_000000014027B330(&tSteps);
    if (tSteps.bHasValue && g_0000000141D22440)
    {
        Steps_14006FB90& tList = tSteps.Value();
        Step_14006FB90* pReached = nullptr;
        for (Step_14006FB90* p = tList.pData, *pEnd = tList.pData + tList.nSize; p != pEnd; ++p)
        {
            long long nTime = g_0000000141D22438 - static_cast<long long>(p->nMinutes) * 60;
            if (nTime > *pNow)
            {
                g_0000000141D22200.Assign(nTime);
                break;
            }
            pReached = p;
        }
        if (pReached)
            nValue = pReached->nValue;
    }
    sub_0000000140BAD9C0(sub_0000000140B8B7B0()->tValue, nValue, bFlag);
}
