extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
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

void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
extern sub_0000000140B4D810_Object g_0000000141D26430;   // 0x0000000141D26430
extern _RTL_SRWLOCK g_0000000141D264C8;   // 0x0000000141D264C8

// A queued unit event (type 0x9A) taken from the shared pool.
struct Event_14036ECC0
{
    Event_14036ECC0* pNext;                 // 0x00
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
    Event_14036ECC0* pFirstEvent;           // 0x168
    Event_14036ECC0* pLastEvent;            // 0x170
};
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

// Takes an event record from the shared pool, fills it as a type 0x9A event, appends it to the unit's event queue and
// updates the unit.
// 0x000000014036ECC0
void sub_000000014036ECC0(D2UnitStrc* pUnit, int nParam1, int nParam2, unsigned short nParam3, unsigned short nParam4,
                          unsigned char nParam5)
{
    AcquireSRWLockExclusive(&g_0000000141D264C8);
    Event_14036ECC0* pEvent = static_cast<Event_14036ECC0*>(sub_0000000140B4DC60(&g_0000000141D26430));
    ReleaseSRWLockExclusive(&g_0000000141D264C8);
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
    sub_0000000140262540(pUnit);
}
