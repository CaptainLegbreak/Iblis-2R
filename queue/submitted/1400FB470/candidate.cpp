#include "D2Assert.h"

#pragma pack(push, 1)
struct EventData_1400FB470
{
    unsigned char pad[5];
    unsigned char type;                     // 0x05
    unsigned short wFirst;                  // 0x06
    unsigned short wSecond;                 // 0x08
    unsigned char nThird;                   // 0x0A
    unsigned char nFourth;                  // 0x0B
    unsigned short wX;                      // 0x0C
    unsigned short wY;                      // 0x0E
};
#pragma pack(pop)

void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
// iblis: differs the object is the event's context here
void sub_00000001400CCE90(int type, void* context, int* data, int count, int flags); // 0x00000001400CCE90
// iblis: differs the unit is the event context and the args a 14-int block; the result is unused here

// Applies the position from the event to the context, then dispatches the event with its four values and the
// fixed kinds 2 and 4.
// 0x00000001400FB470
void sub_00000001400FB470(void* context, const EventData_1400FB470* event)
{
    D2_ASSERT(context);
    struct Data
    {
        int nFirst, nUnused04;
        int nSecond, nUnused0C;
        unsigned long long nThird;
        unsigned long long nKind;
        unsigned long long nUnused20;
        unsigned long long nKind2;
        int nFourth, nUnused34;
    } data;
    sub_00000001400CA530(context, event->wX, event->wY, 0, 0, 0);
    data.nFirst = event->wFirst;
    data.nSecond = event->wSecond;
    data.nThird = event->nThird;
    data.nFourth = event->nFourth;
    data.nUnused04 = 0;
    data.nUnused0C = 0;
    data.nKind = 2;
    data.nUnused20 = 0;
    data.nKind2 = 4;
    data.nUnused34 = 0;
    sub_00000001400CCE90(event->type, context, (int*)&data, 1, 0);
}
