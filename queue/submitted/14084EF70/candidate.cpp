#include <atomic>

struct Value_14084EF70
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08

    Value_14084EF70(const Value_14084EF70& t) : p0(t.p0), p8(t.p8) {}
};
struct Setting_14084EF70
{
    unsigned int nName;                     // 0x00
    Value_14084EF70 tValue;                 // 0x08
    unsigned long long n18;                 // 0x18
};
// Settings of a frame, sorted by the hash of their name.
struct SettingList_14084EF70
{
    Setting_14084EF70* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Setting_14084EF70* LowerBound(unsigned int nName) const
    {
        Setting_14084EF70* pFirst = pData;
        Setting_14084EF70* pLast = pData + nCount;
        while (pFirst != pLast)
        {
            Setting_14084EF70* pMiddle = pFirst + (pLast - pFirst) / 2;
            if (pMiddle->nName < nName)
                pFirst = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        return pFirst;
    }
    const Setting_14084EF70* Find(const unsigned int& nName) const
    {
        const Setting_14084EF70* pEnd = pData + nCount;
        const Setting_14084EF70* pFound = LowerBound(nName);
        if (pFound == pEnd)
            return pFound;
        return !(nName < pFound->nName) ? pFound : pEnd;
    }
};

struct Scheduler_14088A860;
void sub_000000014088A860(Scheduler_14088A860* pScheduler);   // 0x000000014088A860
struct Waiters_14084EF70
{
    char a0000[0x3320];
    std::atomic<unsigned int> nHave;        // 0x3320
    std::atomic<unsigned int> nReady;       // 0x3324
};
// Something others wait for: its bit in the scheduler that keeps the waiting ones.
struct Signal_14084EF70
{
    unsigned int nBit;                      // 0x00
    unsigned int nName;                     // 0x04
    Waiters_14084EF70* pWaiters;            // 0x08

    void Raise() const
    {
        pWaiters->nHave.fetch_or(1u << nBit);
        if (pWaiters->nReady)
            sub_000000014088A860((Scheduler_14088A860*)pWaiters);
    }
};
struct SignalList_14084EF70
{
    Signal_14084EF70* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    const Signal_14084EF70* Find(unsigned int nName) const
    {
        const Signal_14084EF70* p = pData;
        const Signal_14084EF70* const pEnd = pData + nCount;
        while (p != pEnd && p->nName != nName)
            ++p;
        return p;
    }
};

struct Frame_14084EF70
{
    char a0000[0x3108];
    SignalList_14084EF70 tSignals;          // 0x3108
    char a3118[0x3838 - 0x3118];
    SettingList_14084EF70 tSettings;        // 0x3838
};
struct Context_140816770;
struct Pass_14084EF70
{
    Context_140816770* pContext;            // 0x00
    char a08[0x18];
    Frame_14084EF70* pFrame;                // 0x20

    Value_14084EF70 GetSetting(const unsigned int& nName) const
    {
        return pFrame->tSettings.Find(nName)->tValue;
    }
};

struct Owner_140816770;
void sub_0000000140816770(Owner_140816770* pOwner, Context_140816770* pContext);   // 0x0000000140816770
struct Effect_14084EF70
{
    void sub_0000000140935DD0(void* p2, Value_14084EF70 tValue, Pass_14084EF70* pPass);   // 0x0000000140935DD0
    void sub_0000000140936000(Pass_14084EF70* pPass);   // 0x0000000140936000
    void sub_00000001409363D0(Value_14084EF70 tValue, Pass_14084EF70* pPass);   // 0x00000001409363D0
};
struct Renderer_14084EF70
{
    char a00000[0x15BB8];
    Effect_14084EF70 tEffect;               // 0x15BB8
};
struct Step_14084EF70
{
    void* p0;                               // 0x00
    Renderer_14084EF70* pRenderer;          // 0x08
};

struct Handle_14084EF70
{
    Renderer_14084EF70* p;                  // 0x00
};
// Render step of one effect: its three parts one after another, with the frame's setting for it; then those who wait for it may go on.
// 0x000000014084EF70
void sub_000000014084EF70(Step_14084EF70* pStep, Pass_14084EF70* pPass)
{
    const Handle_14084EF70 tRenderer = { pStep->pRenderer };
    sub_0000000140816770((Owner_140816770*)tRenderer.p, pPass->pContext);
    const Value_14084EF70 tSetting = pPass->GetSetting(0xEFEB1774);
    // nullptr: the callee never reads it, and what the original passes is not known.
    tRenderer.p->tEffect.sub_0000000140935DD0(nullptr, tSetting, pPass);
    tRenderer.p->tEffect.sub_0000000140936000(pPass);
    tRenderer.p->tEffect.sub_00000001409363D0(tSetting, pPass);
    pPass->pFrame->tSignals.Find(0x6793D380)->Raise();
}
