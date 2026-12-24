struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000141450870_Value
{
    unsigned long long nLow;
    unsigned long long nHigh;
};

struct sub_0000000141450870_Guarded
{
    _RTL_SRWLOCK tLock;                  // 0x00
    sub_0000000141450870_Value tValue;   // 0x08
};

struct sub_0000000141450870_Object
{
    char aUnk000[0x678];
    sub_0000000141450870_Guarded tGuarded;   // 0x678
};

// 0x0000000141450870
bool sub_0000000141450870(sub_0000000141450870_Object* pObject, int nKind, sub_0000000141450870_Value* pOut)
{
    if (nKind == 2)
    {
        sub_0000000141450870_Guarded* pGuarded = &pObject->tGuarded;
        AcquireSRWLockExclusive(&pGuarded->tLock);
        sub_0000000141450870_Value tValue = pGuarded->tValue;
        ReleaseSRWLockExclusive(&pGuarded->tLock);
        *pOut = tValue;
        return true;
    }
    return false;
}
