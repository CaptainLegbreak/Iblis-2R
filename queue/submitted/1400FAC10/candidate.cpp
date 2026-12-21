#include "D2Assert.h"

#pragma pack(push, 1)
struct EventData_1400FAC10
{
    unsigned char pad[6];
    unsigned char type;                     // 0x06
    unsigned short wFirst;                  // 0x07
    unsigned short wSecond;                 // 0x09
    unsigned char nThird;                   // 0x0B
    unsigned short wX;                      // 0x0C
    unsigned short wY;                      // 0x0E
};
#pragma pack(pop)

void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
// iblis: differs the object is the event's context here
void sub_00000001400CCE90(int type, void* context, int* data, int count, int flags); // 0x00000001400CCE90
// iblis: differs the unit is the event context and the args a 14-int block; the result is unused here

// Applies the position from the event to the context, then dispatches the event with its three values.
// 0x00000001400FAC10
void sub_00000001400FAC10(void* context, const EventData_1400FAC10* event)
{
    D2_ASSERT(context);
    int data[14] = {};
    data[0] = event->wFirst;
    data[2] = event->wSecond;
    data[4] = event->nThird;
    sub_00000001400CA530(context, event->wX, event->wY, 0, 0, 0);
    sub_00000001400CCE90(event->type, context, data, 1, 0);
}
