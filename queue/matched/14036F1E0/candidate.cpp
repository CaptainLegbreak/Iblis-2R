extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// A 0x30-byte queued command: the next link, its kind and a 16-bit value.
struct Command_14036F1E0
{
    Command_14036F1E0* pNext;               // 0x00
    unsigned char nKind;                    // 0x08
    char pad09[7];
    unsigned short nValue;                  // 0x10
    char pad12[0x1E];
};

struct D2UnitStrc
{
    char pad000[0x168];
    Command_14036F1E0* pHead;               // 0x168
    Command_14036F1E0* pTail;               // 0x170
};

void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
extern sub_0000000140B4D810_Object g_0000000141D26430;   // 0x0000000141D26430
extern _RTL_SRWLOCK g_0000000141D264C8;   // 0x0000000141D264C8
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

// Takes a command from the shared pool under its lock, clears it, makes it kind 0xA4 with the value, appends it to
// the unit's command queue (head +0x168, tail +0x170) and hands the unit to 0x140262540.
// 0x000000014036F1E0
void sub_000000014036F1E0(D2UnitStrc* pUnit, unsigned short nValue)
{
    AcquireSRWLockExclusive(&g_0000000141D264C8);
    Command_14036F1E0* pCommand = (Command_14036F1E0*)sub_0000000140B4DC60(&g_0000000141D26430);
    ReleaseSRWLockExclusive(&g_0000000141D264C8);
    memset(pCommand, 0, sizeof(Command_14036F1E0));
    pCommand->nKind = 0xA4;
    pCommand->nValue = nValue;
    if (!pUnit->pHead)
        pUnit->pHead = pCommand;
    if (pUnit->pTail)
        pUnit->pTail->pNext = pCommand;
    pUnit->pTail = pCommand;
    sub_0000000140262540(pUnit);
}
