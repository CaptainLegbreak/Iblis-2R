#include "D2Assert.h"

#pragma pack(push, 1)
struct Event_1400FF080
{
    unsigned char nType;                   // 0x00
    unsigned short nId;                    // 0x01
    int nValue;                            // 0x03
};
#pragma pack(pop)

struct Slot_1400FF080
{
    unsigned short nId;                    // 0x00
    int nValue;                            // 0x04
    int bUsed;                             // 0x08
    int unk0x0C;
};

extern Slot_1400FF080 g_0000000141EDAEBC[10];   // 0x0000000141EDAEBC

// Stores the event's id and value in the first free slot, if any.
// 0x00000001400FF080
void sub_00000001400FF080(Event_1400FF080* pEvent)
{
    D2_ASSERT(pEvent);
    Event_1400FF080 tEvent = *pEvent;
    for (int i = 0; i < 10; ++i)
    {
        if (!g_0000000141EDAEBC[i].bUsed)
        {
            Slot_1400FF080* pSlot = &g_0000000141EDAEBC[i];
            pSlot->nId = tEvent.nId;
            pSlot->nValue = tEvent.nValue;
            pSlot->bUsed = 1;
            return;
        }
    }
}
