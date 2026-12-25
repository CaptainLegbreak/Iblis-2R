// Stores a new text and code under the state's lock and marks it as set.
struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

struct TextRef_140156D70;
struct Result_140156D70
{
    char aData[0x30];
};
Result_140156D70* sub_0000000140156D70(Result_140156D70* pOut, const TextRef_140156D70* pRef);   // 0x0000000140156D70

struct State_140618420
{
    char aUnknown0000[0x1288];
    void* pLock;                            // 0x1288
    Result_140156D70 tText;                 // 0x1290
    int nCode;                              // 0x12C0
    bool bSet;                              // 0x12C4
};
struct Lock_140618420
{
    void** ppLock;

    explicit Lock_140618420(void** pp) : ppLock(pp) { AcquireSRWLockExclusive((_RTL_SRWLOCK_STUB*)ppLock); }
    ~Lock_140618420() { ReleaseSRWLockExclusive((_RTL_SRWLOCK_STUB*)ppLock); }
};
struct Callback_140618420
{
    void* pVtbl;                            // 0x00
    State_140618420* pState;                // 0x08
};

// 0x0000000140618420
void sub_0000000140618420(Callback_140618420* pThis, const TextRef_140156D70* pText, const int* pCode)
{
    int nCode = *pCode;
    Lock_140618420 tLock(&pThis->pState->pLock);
    sub_0000000140156D70(&pThis->pState->tText, pText);
    State_140618420* pState = pThis->pState;
    pState->nCode = nCode;
    if (!pState->bSet)
        pState->bSet = true;
}
