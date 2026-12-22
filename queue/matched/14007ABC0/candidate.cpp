// 0x000000014007ABC0  pick the value of the last schedule entry already reached (entries are minutes before an end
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Step_14007ABC0
{
    int nMinutes;   // 0x00
    int nValue;     // 0x04
};

// The engine's vector: the capacity's top bit is set while it does not own its data.
struct Steps_14007ABC0
{
    Step_14007ABC0* pData;          // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    ~Steps_14007ABC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct OptionalSteps_14007ABC0
{
    alignas(8) char aStorage[sizeof(Steps_14007ABC0)];  // 0x00
    bool bHasValue;                                     // 0x18

    Steps_14007ABC0& Value() { return *reinterpret_cast<Steps_14007ABC0*>(aStorage); }
    ~OptionalSteps_14007ABC0()
    {
        if (bHasValue)
            Value().~Steps_14007ABC0();
    }
};

void sub_00000001402C4420(OptionalSteps_14007ABC0* pResult); // 0x00000001402C4420

struct Registry_140C062C0
{
    char pad[0x50B5F0];
    char tValue[1];     // 0x50B5F0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C288B0(void* pTarget, int nValue, bool bFlag); // 0x0000000140C288B0

// When the schedule next changes, if it does.
struct OptionalTime_14007ABC0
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
extern OptionalTime_14007ABC0 g_0000000141E11430; // 0x0000000141E11430
extern long long g_0000000141E11678; // 0x0000000141E11678
extern bool g_0000000141E11680; // 0x0000000141E11680

// 0x000000014007ABC0
void sub_000000014007ABC0(const long long* pNow, bool bFlag)
{
    g_0000000141E11430.Reset();
    int nValue = 0;
    OptionalSteps_14007ABC0 tSteps;
    sub_00000001402C4420(&tSteps);
    if (tSteps.bHasValue && g_0000000141E11680)
    {
        Steps_14007ABC0& tList = tSteps.Value();
        Step_14007ABC0* pReached = nullptr;
        for (Step_14007ABC0* p = tList.pData, *pEnd = tList.pData + tList.nSize; p != pEnd; ++p)
        {
            long long nTime = g_0000000141E11678 - static_cast<long long>(p->nMinutes) * 60;
            if (nTime > *pNow)
            {
                g_0000000141E11430.Assign(nTime);
                break;
            }
            pReached = p;
        }
        if (pReached)
            nValue = pReached->nValue;
    }
    sub_0000000140C288B0(sub_0000000140C062C0()->tValue, nValue, bFlag);
}
