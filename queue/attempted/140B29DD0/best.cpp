// Whether an async operation has completed: looks the operation's key up in the tracker's table and reads its
// done flag (+0x31); a missing entry counts as done. Logs and answers false when there is no tracker.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long long _InterlockedExchangeAdd64(long long volatile* pAddend, long long nValue);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchangeAdd64)
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

class Entry_140B29DD0
{
public:
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
    char pad0C[0x31 - 0x0C];
    bool bPending;                          // 0x31
};
struct Found_140B29DD0
{
    Entry_140B29DD0* pEntry;                // 0x00
    long long volatile* pLock;              // 0x08

    ~Found_140B29DD0()
    {
        if (pLock)
            _InterlockedExchangeAdd64(pLock, 1);
        if (pEntry && _InterlockedExchangeAdd(&pEntry->nRefs, -1) == 1)
            pEntry->Destroy();
    }
};
struct Table_140B29DD0;
Found_140B29DD0 sub_0000000140B2DE00(Table_140B29DD0* pTable, unsigned long long nKey);   // 0x0000000140B2DE00

struct Tracker_140B29DD0
{
    void* pVtbl;                            // 0x00
    unsigned char aTable[1];                // 0x08
};
struct Operation_140B29DD0
{
    unsigned long long nKey;                // 0x00
};
struct Owner_140B29DD0
{
    char pad000[0x138];
    Tracker_140B29DD0* pTracker;            // 0x138

    bool IsComplete(const Operation_140B29DD0* pOperation);
};

// 0x0000000140B29DD0
bool Owner_140B29DD0::IsComplete(const Operation_140B29DD0* pOperation)
{
    if (!pTracker)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to check for async op completion. Invalid tact instance.");
        return false;
    }
    Found_140B29DD0 tFound = sub_0000000140B2DE00((Table_140B29DD0*)pTracker->aTable, pOperation->nKey);
    if (!tFound.pEntry)
        return true;
    return !tFound.pEntry->bPending;
}
