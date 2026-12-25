struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Result_140156D70;
struct TextRef_140156D70;
struct Owner_1406184B0
{
    char pad0000[0x1288];
    void* pLock;                            // 0x1288
    void* pList;                            // 0x1290
};
Result_140156D70* sub_0000000140156D70(Result_140156D70* pOut, const TextRef_140156D70* pRef);   // 0x0000000140156D70
struct Lock_1406184B0
{
    _RTL_SRWLOCK* pLock;
    Lock_1406184B0(void** p) : pLock(reinterpret_cast<_RTL_SRWLOCK*>(p)) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1406184B0() { ReleaseSRWLockExclusive(pLock); }
};
struct Callback_1406184B0
{
    void* pVtbl;                            // 0x00
    Owner_1406184B0* pOwner;                     // 0x08
};

// Converts the text into the owner's value under its lock, when the flag is set.
// 0x00000001406184B0
void sub_00000001406184B0(Callback_1406184B0* pThis, const bool* pOk, const TextRef_140156D70* pItem)
{
    if (*pOk)
    {
        Lock_1406184B0 tLock(&pThis->pOwner->pLock);
        sub_0000000140156D70(reinterpret_cast<Result_140156D70*>(&pThis->pOwner->pList), pItem);
    }
}
