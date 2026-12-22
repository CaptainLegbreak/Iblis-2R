// Applies the position from the event to the context, then dispatches the event with its three values and the
// fixed 2 and 4 in its argument block (a sibling of the verified 0x1400FAC10).
#include "D2Assert.h"

#pragma pack(push, 1)
struct EventData_1400FB560
{
    unsigned char pad[5];
    unsigned char type;                     // 0x05
    unsigned char nFirst;                   // 0x06
    unsigned int nSecond;                   // 0x07
    unsigned char nThird;                   // 0x0B
    unsigned short wX;                      // 0x0C
    unsigned short wY;                      // 0x0E
};
#pragma pack(pop)

struct EventArgs_1400FB560
{
    int nFirst;                             // 0x00
    int nUnused04;                          // 0x04
    int nSecond;                            // 0x08
    int nUnused0C;                          // 0x0C
    long long nThird;                       // 0x10
    long long nKind;                        // 0x18
    long long nUnused20;                    // 0x20
    int nCount;                             // 0x28
    int nUnused2C;                          // 0x2C
    int nUnused30;                          // 0x30
    int nUnused34;                          // 0x34
};

void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
// iblis: differs the object is the event's context here
void sub_00000001400CCE90(int type, void* context, int* data, int count, int flags); // 0x00000001400CCE90
// iblis: differs the unit is the event context and the args a 14-int block; the result is unused here

// 0x00000001400FB560
void sub_00000001400FB560(void* context, const EventData_1400FB560* event)
{
    D2_ASSERT(context);
    EventArgs_1400FB560 tArgs;
    sub_00000001400CA530(context, event->wX, event->wY, 0, 0, 0);
    tArgs.nFirst = event->nFirst;
    tArgs.nUnused04 = 0;
    tArgs.nSecond = event->nSecond;
    tArgs.nUnused0C = 0;
    tArgs.nThird = event->nThird;
    tArgs.nKind = 2;
    tArgs.nUnused20 = 0;
    tArgs.nCount = 4;
    tArgs.nUnused2C = 0;
    tArgs.nUnused30 = 0;
    tArgs.nUnused34 = 0;
    sub_00000001400CCE90(event->type, context, (int*)&tArgs, 1, 0);
}
