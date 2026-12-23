typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Lock_141329650
{
    CRITICAL_SECTION tSection;
};

struct Holder_00000001413296D0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
};

Lock_141329650* sub_0000000141329650();   // 0x0000000141329650
Holder_00000001413296D0* sub_00000001413296D0();   // 0x00000001413296D0
void sub_000000014132A570(void* a1, void* a2);   // 0x000000014132A570

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Writer1403265B0;
void sub_00000001403265B0(Writer1403265B0* pWriter);   // 0x00000001403265B0

extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
extern const char g_0000000141732110[];   // 0x0000000141732110
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct OwnedText_14132B4D0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10 (negative: not owned)

    ~OwnedText_14132B4D0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct Stream_14132B4D0
{
    char pad00[0x10];
    OwnedText_14132B4D0 tTextA;             // 0x10
    char pad28[0x38 - 0x28];
    OwnedText_14132B4D0 tTextB;             // 0x38
    char pad50[0x68 - 0x50];
    const int* pVbTable;                    // 0x68
    char tWriter[0xD8 - 0x70];              // 0x70
    const void* pVTableD8;                  // 0xD8
    char padE0[0xF0 - 0xE0];
    bool bRegistered;                       // 0xF0
};

// Destructor of a log stream: tells the innermost registered sink it is going away, then tears down its members.
// 0x000000014132B4D0
void sub_000000014132B4D0(Stream_14132B4D0* pStream)
{
    if (pStream->bRegistered)
    {
        if (g_0000000141EBD620 && g_0000000141EBD620 != GetCurrentThreadId())
        {
            Lock_141329650* pLock = sub_0000000141329650();
            EnterCriticalSection(&pLock->tSection);
            Holder_00000001413296D0* pList = sub_00000001413296D0();
            if (pList->nCount)
                sub_000000014132A570(pList->pData[pList->nCount - 1], pStream);
            LeaveCriticalSection(&pLock->tSection);
        }
        else
        {
            Holder_00000001413296D0* pList = sub_00000001413296D0();
            if (pList->nCount)
                sub_000000014132A570(pList->pData[pList->nCount - 1], pStream);
        }
    }
    sub_00000001403265B0((Writer1403265B0*)pStream->tWriter);
    *(const void**)((char*)pStream + 0x68 + pStream->pVbTable[1]) = g_0000000141732110;
    pStream->pVTableD8 = g_00000001417320E0;
    pStream->tTextB.~OwnedText_14132B4D0();
    pStream->tTextA.~OwnedText_14132B4D0();
}
