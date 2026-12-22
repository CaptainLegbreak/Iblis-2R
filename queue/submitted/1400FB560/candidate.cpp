#include "D2Assert.h"

#pragma pack(push, 1)
struct EventData_1400FB560
{
    unsigned char pad[5];
    unsigned char type;                     // 0x05
    unsigned char nFirst;                   // 0x06
    int nSecond;                            // 0x07
    unsigned char nThird;                   // 0x0B
    unsigned short wX;                      // 0x0C
    unsigned short wY;                      // 0x0E
};
#pragma pack(pop)

#pragma pack(push, 4)
struct Tail_1400FB560
{
    int nKind;
    long long nUnused04;
    int nUnused0C;
};
#pragma pack(pop)

void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
// iblis: differs the object is the event's context here
void sub_00000001400CCE90(int type, void* context, int* data, int count, int flags); // 0x00000001400CCE90
// iblis: differs the unit is the event context and the args a 14-int block; the result is unused here

// Applies the position from the event to the context, then dispatches the event with its three values and the
// fixed kinds 2 and 4.
// 0x00000001400FB560
void sub_00000001400FB560(void* context, const EventData_1400FB560* event)
{
    D2_ASSERT(context);
    struct Data
    {
        int nFirst, nUnused04;
        int nSecond, nUnused0C;
        unsigned long long nThird;
        unsigned long long nKind;
        unsigned long long nUnused20;
        Tail_1400FB560 tTail;
    } data;
    sub_00000001400CA530(context, event->wX, event->wY, 0, 0, 0);
    int o_nSecond = event->nSecond;
    int& nSecond = o_nSecond;
    data.nFirst = event->nFirst;
    data.nSecond = nSecond;
    data.nThird = event->nThird;
    data.nUnused04 = 0;
    data.nUnused0C = 0;
    data.nKind = 2;
    data.nUnused20 = 0;
    data.tTail.nUnused04 = 0;
    data.tTail.nUnused0C = 0;
    data.tTail.nKind = 4;
    sub_00000001400CCE90(event->type, context, (int*)&data, 1, 0);
}
