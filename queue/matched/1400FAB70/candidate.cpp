#include "D2Assert.h"

struct EventData
{
    unsigned char pad[6];
    unsigned char type;
    unsigned char index;
    int value;
};

struct D2UnitStrc;
struct EventArgs_1400CCE90;
int sub_00000001400CCE90(int nEvent, D2UnitStrc* pUnit, EventArgs_1400CCE90* pArgs, int nValue, int nAltValue);   // 0x00000001400CCE90

// 0x00000001400FAB70
void sub_1400FAB70_DispatchEvent(void* context, const EventData* event)
{
    int value = event->value;
    D2_ASSERT(context);
    int data[14] = {};
    data[0] = event->index;
    data[2] = value;
    sub_00000001400CCE90(event->type, (D2UnitStrc*)context, (EventArgs_1400CCE90*)data, 1, 0);
}

