extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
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

void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern sub_0000000140BC7BB0_Object g_0000000141E156B0;   // 0x0000000141E156B0
extern _RTL_SRWLOCK g_0000000141E15748;   // 0x0000000141E15748

// A queued unit event (type 0x23) taken from the shared pool.
struct Event_1403BAFB0
{
    Event_1403BAFB0* pNext;                 // 0x00
    unsigned char nType;                    // 0x08
    char unk0x09[0x07];
    int nParam3;                            // 0x10
    unsigned short nParam2;                 // 0x14
    unsigned char nParam1;                  // 0x16
    char unk0x17[0x19];
};

struct D2UnitStrc
{
    char unk0x00[0x168];
    Event_1403BAFB0* pFirstEvent;           // 0x168
    Event_1403BAFB0* pLastEvent;            // 0x170
};
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// Takes an event record from the shared pool, fills it as a type 0x23 event, appends it to the unit's event queue and
// updates the unit.
// 0x00000001403BAFB0
void sub_00000001403BAFB0(D2UnitStrc* pUnit, int nParam1, unsigned short nParam2, int nParam3)
{
    AcquireSRWLockExclusive(&g_0000000141E15748);
    Event_1403BAFB0* pEvent = static_cast<Event_1403BAFB0*>(sub_0000000140BC8000(&g_0000000141E156B0));
    ReleaseSRWLockExclusive(&g_0000000141E15748);
    memset(pEvent, 0, sizeof(*pEvent));
    pEvent->nType = 0x23;
    pEvent->nParam1 = static_cast<unsigned char>(nParam1);
    pEvent->nParam2 = nParam2;
    pEvent->nParam3 = nParam3;
    if (!pUnit->pFirstEvent)
        pUnit->pFirstEvent = pEvent;
    if (pUnit->pLastEvent)
        pUnit->pLastEvent->pNext = pEvent;
    pUnit->pLastEvent = pEvent;
    sub_00000001402AA2B0(pUnit);
}
