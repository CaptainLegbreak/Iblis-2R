struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_00000001414DEEA0_Value
{
    unsigned long long nLow;
    unsigned long long nHigh;
};

struct sub_00000001414DEEA0_Guarded
{
    _RTL_SRWLOCK tLock;                  // 0x00
    sub_00000001414DEEA0_Value tValue;   // 0x08
};

struct sub_00000001414DEEA0_Object
{
    char aUnk000[0x678];
    sub_00000001414DEEA0_Guarded tGuarded;   // 0x678
};

// 0x00000001414DEEA0
bool sub_00000001414DEEA0(sub_00000001414DEEA0_Object* pObject, int nKind, sub_00000001414DEEA0_Value* pOut)
{
    if (nKind == 2)
    {
        sub_00000001414DEEA0_Guarded* pGuarded = &pObject->tGuarded;
        AcquireSRWLockExclusive(&pGuarded->tLock);
        sub_00000001414DEEA0_Value tValue = pGuarded->tValue;
        ReleaseSRWLockExclusive(&pGuarded->tLock);
        *pOut = tValue;
        return true;
    }
    return false;
}
