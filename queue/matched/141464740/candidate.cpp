#include <algorithm>
#include <iterator>

struct Message_141464740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual unsigned long long GetSize();
};

struct MessagePtr_141464740
{
    Message_141464740* pObject;             // 0x00
    void* pRep;                             // 0x08

    explicit operator bool() const { return pObject != nullptr; }
};

struct Queue_1414648B0
{
    unsigned int nLimit;                    // 0x00
    unsigned int pad04;
    void* pData;                            // 0x08
    unsigned long long nCount;              // 0x10
};

struct Settings_141464740
{
    char _unk0x00[0xB8];
    bool bMultipart;                        // 0xB8
};

template <typename T> inline const T& Max_141464740(const T& a, const T& b) { const T* p = &a; if (a < b) p = &b; return *p; }
struct Metrics_141464740
{
    char _unk0x000[0x90];
    unsigned long long nMostQueued;         // 0x90
    char _unk0x098[0x1D8 - 0x98];
    unsigned long long nQueued;             // 0x1D8
    char _unk0x1E0[8];

    void SetQueued(unsigned long long n)
    {
        nQueued = n;
        nMostQueued = Max_141464740(nMostQueued, n);
    }
};

struct Source_0000000141462C30;
struct Owner_0000000141462C30
{
    Metrics_141464740 aEntries[2];          // 0x000

    void Add(Source_0000000141462C30* pSource);   // 0x0000000141462C30

    void SetQueued(unsigned long long nQueued)
    {
        ForEach([nQueued](Metrics_141464740& tEntry) { tEntry.SetQueued(nQueued); });
    }
    template <typename F> void ForEach(F f) { std::for_each(std::begin(aEntries), std::end(aEntries), f); }
};

int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
unsigned long long sub_00000001414703B0(unsigned long long nSize);   // 0x00000001414703B0
bool sub_00000001414648B0(Queue_1414648B0* pQueue, MessagePtr_141464740* pMessage);   // 0x00000001414648B0
// iblis: differs the callee only hands the message on to the array's push in rdx, which its own source leaves out

struct MessageEnqueuer_141464740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual unsigned long long GetSizeLimit();
    Queue_1414648B0* pQueue;                // 0x08
    char _unk0x10[0x10];
    Owner_0000000141462C30* pMetrics;       // 0x20
    Settings_141464740* pSettings;          // 0x28

    bool Push(MessagePtr_141464740& tMessage)
    {
        if (!tMessage)
            return false;
        if (!sub_00000001414648B0(pQueue, &tMessage))
        {
            pMetrics->Add((Source_0000000141462C30*)tMessage.pObject);
            return false;
        }
        pMetrics->SetQueued(pQueue->nCount);
        return true;
    }

    static unsigned long long GetFullSize(MessagePtr_141464740& tMessage, bool bMultipart)
    {
        const unsigned long long nSize = tMessage.pObject->GetSize();
        const unsigned long long nHeader = bMultipart ? sub_00000001414703B0(nSize) : 0;
        return nSize + 14 + nHeader;
    }

    bool sub_0000000141464740(MessagePtr_141464740& tMessage);   // 0x0000000141464740
};

// Puts a pending telemetry message into the queue. One that is too large, or finds the queue full, counts as dropped.
// 0x0000000141464740
bool MessageEnqueuer_141464740::sub_0000000141464740(MessagePtr_141464740& tMessage)
{
    if (!tMessage)
    {
        if (sub_000000014144F570() && sub_000000014144F570() <= 5)
            sub_0000000140B57020("Telemetry", 5, "<>", 0, "NULL pendingMessage");
        return false;
    }
    if (GetFullSize(tMessage, pSettings->bMultipart) > GetSizeLimit())
    {
        pMetrics->Add((Source_0000000141462C30*)tMessage.pObject);
        return false;
    }
    return Push(tMessage);
}
