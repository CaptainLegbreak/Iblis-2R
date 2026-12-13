struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Inner_140F5DF40
{
    char pad00[0x10];               // 0x00
    void* pTarget;                  // 0x10
};

void sub_0000000140EFD280(void* pTarget);   // 0x0000000140EFD280

struct Object_140F5DF40
{
    char pad00[0x10];               // 0x00
    Inner_140F5DF40* pInner;        // 0x10
    char pad18[8];                  // 0x18
    CRITICAL_SECTION tLock;         // 0x20
    char pad48[8];                  // 0x48
    int n50;                        // 0x50
    char pad54[0xc];                // 0x54
    int n60;                        // 0x60
    char pad64[0xc];                // 0x64
    int n70;                        // 0x70
    char pad74[4];                  // 0x74
    volatile int nActive;           // 0x78
    char pad7C[0xa8 - 0x7c];        // 0x7C
    int nA8;                        // 0xA8
};

// 0x0000000140F5DF40
// Notifies the inner target when active, then clears the three counters under the lock and the 0xA8 field after it.
void sub_0000000140F5DF40(Object_140F5DF40* pObject)
{
    if (pObject->nActive && pObject->pInner && pObject->pInner->pTarget)
        sub_0000000140EFD280(pObject->pInner->pTarget);
    EnterCriticalSection(&pObject->tLock);
    pObject->n50 = 0;
    pObject->n60 = 0;
    pObject->n70 = 0;
    LeaveCriticalSection(&pObject->tLock);
    pObject->nA8 = 0;
}
