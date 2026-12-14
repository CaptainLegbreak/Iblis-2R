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

// A queued unit event (type 0x9A) taken from the shared pool.
struct Event_1403BA9F0
{
    Event_1403BA9F0* pNext;                 // 0x00
    unsigned char nType;                    // 0x08
    char unk0x09[0x07];
    unsigned short nParam1;                 // 0x10
    unsigned char nParam2;                  // 0x12
    char unk0x13[0x01];
    unsigned short nParam3;                 // 0x14
    unsigned short nParam4;                 // 0x16
    unsigned char nParam5;                  // 0x18
    char unk0x19[0x17];
};

struct D2UnitStrc
{
    char unk0x00[0x168];
    Event_1403BA9F0* pFirstEvent;           // 0x168
    Event_1403BA9F0* pLastEvent;            // 0x170
};
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// Takes an event record from the shared pool, fills it as a type 0x9A event, appends it to the unit's event queue and
// updates the unit.
// 0x00000001403BA9F0
void sub_00000001403BA9F0(D2UnitStrc* pUnit, int nParam1, int nParam2, unsigned short nParam3, unsigned short nParam4,
                          unsigned char nParam5)
{
    AcquireSRWLockExclusive(&g_0000000141E15748);
    Event_1403BA9F0* pEvent = static_cast<Event_1403BA9F0*>(sub_0000000140BC8000(&g_0000000141E156B0));
    ReleaseSRWLockExclusive(&g_0000000141E15748);
    memset(pEvent, 0, sizeof(*pEvent));
    pEvent->nParam4 = nParam4;
    pEvent->nParam5 = nParam5;
    pEvent->nType = 0x9A;
    pEvent->nParam1 = static_cast<unsigned short>(nParam1);
    pEvent->nParam2 = static_cast<unsigned char>(nParam2);
    pEvent->nParam3 = nParam3;
    if (!pUnit->pFirstEvent)
        pUnit->pFirstEvent = pEvent;
    if (pUnit->pLastEvent)
        pUnit->pLastEvent->pNext = pEvent;
    pUnit->pLastEvent = pEvent;
    sub_00000001402AA2B0(pUnit);
}
