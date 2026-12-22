// 0x00000001403AEB70  queue an event of kind 0x583 for a unit (its room, three values) and return the event node
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct HeapAllocator_1403AEB70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
extern char allocator[]; // 0x0000000141D0B100
// iblis: differs this unit only needs its address, as the other units that declare it as char[]
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014027EBF0

struct Params_1403AEB70
{
    int nType;                      // 0x00
    int n04;                        // 0x04
    long long n08;                  // 0x08
    D2UnitStrc* pUnit;              // 0x10
    long long n18;                  // 0x18
    int nFirst;                     // 0x20
    int nSecond;                    // 0x24
    int nThird;                     // 0x28
    int n2C;                        // 0x2C
    long long n30, n38, n40, n48, n50;   // 0x30
};

struct Event_1403AEB70
{
    void* p00;                      // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    D2ActiveRoomStrc* pRoom;        // 0x18
    void* p20;                      // 0x20
    Params_1403AEB70* pParams;      // 0x28
    int n30;                        // 0x30
    int nFirst;                     // 0x34
    int nSecond;                    // 0x38
    int nThird;                     // 0x3C
};

struct Game_1403AEB70
{
    char pad000[0x106];
    unsigned char nQueue;           // 0x106
};
void sub_00000001402DFEC0(unsigned char nQueue, Event_1403AEB70* pEvent); // 0x00000001402DFEC0

// 0x00000001403AEB70
Event_1403AEB70* sub_00000001403AEB70(Game_1403AEB70* pGame, D2UnitStrc* pUnit, int nThird, int nFirst, int nSecond)
{
    Params_1403AEB70 tParams{};
    tParams.nType = 0x583;
    tParams.pUnit = pUnit;
    tParams.nFirst = nFirst;
    tParams.nSecond = nSecond;
    tParams.nThird = nThird;
    sub_00000001407D0100();
    Event_1403AEB70* pEvent = static_cast<Event_1403AEB70*>(reinterpret_cast<HeapAllocator_1403AEB70*>(allocator)->Allocate(sizeof(Event_1403AEB70), 0x10));
    pEvent->p10 = nullptr;
    pEvent->pRoom = nullptr;
    pEvent->p20 = nullptr;
    pEvent->pParams = nullptr;
    pEvent->n30 = 0;
    pEvent->nFirst = 0;
    pEvent->nSecond = 0;
    pEvent->nThird = 0;
    pEvent->p00 = nullptr;
    pEvent->p08 = nullptr;
    pEvent->pRoom = UNITS_GetRoom(pUnit);
    pEvent->p20 = nullptr;
    pEvent->pParams = &tParams;
    pEvent->n30 = 0;
    pEvent->nFirst = nFirst;
    pEvent->nSecond = nSecond;
    pEvent->nThird = nThird;
    sub_00000001402DFEC0(pGame->nQueue, pEvent);
    return pEvent;
}
