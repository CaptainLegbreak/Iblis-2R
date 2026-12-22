#include "D2Assert.h"

struct EventData
{
    unsigned char pad[6];
    unsigned char type;
    unsigned char index;
    int value;
};

void sub_00000001400CCE90(int type, void* context, int* data, int count, int flags); // 0x00000001400CCE90

// 0x00000001400FAB70
void sub_1400FAB70_DispatchEvent(void* context, const EventData* event)
{
    int value = event->value;
    D2_ASSERT(context);
    int data[14] = {};
    data[0] = event->index;
    data[2] = value;
    sub_00000001400CCE90(event->type, context, data, 1, 0);
}

