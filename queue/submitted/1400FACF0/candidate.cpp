#include "D2Assert.h"

#pragma pack(push, 1)
struct EventData_1400FACF0
{
    unsigned char pad[6];
    unsigned char type;                     // 0x06
    unsigned char nFirst;                   // 0x07
    int nSecond;                            // 0x08
    unsigned short wX;                      // 0x0C
    unsigned short wY;                      // 0x0E
};
#pragma pack(pop)

void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
// iblis: differs the object is the event's context here
void sub_00000001400CCE90(int type, void* context, int* data, int count, int flags); // 0x00000001400CCE90
// iblis: differs the unit is the event context and the args a 14-int block; the result is unused here

// Applies the position from the event to the context, then dispatches the event with its two values.
// 0x00000001400FACF0
void sub_00000001400FACF0(void* context, const EventData_1400FACF0* event)
{
    int nSecond = event->nSecond;
    D2_ASSERT(context);
    int data[14] = {};
    data[0] = event->nFirst;
    data[2] = nSecond;
    sub_00000001400CA530(context, event->wX, event->wY, 0, 0, 0);
    sub_00000001400CCE90(event->type, context, data, 1, 0);
}
