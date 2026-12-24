// 0x00000001400E50E0: marks the event in byte 1 of the packet as seen and runs its handler from the table, if any.
#include "D2Assert.h"

struct Packet_1400E50E0
{
    unsigned char nUnk00;
    unsigned char nEvent;                   // 0x01
};

typedef void (*Handler_1400E50E0)();
extern unsigned int g_0000000141DE56B0;   // 0x0000000141DE56B0
extern Handler_1400E50E0 g_0000000141569FD0[];   // 0x0000000141569FD0

// 0x00000001400E50E0
void sub_00000001400E50E0(Packet_1400E50E0* pPacket)
{
    unsigned int nEvent = pPacket->nEvent;
    D2_ASSERT(nEvent < 32);
    D2_ASSERT(nEvent < 20);
    g_0000000141DE56B0 |= 1 << nEvent;
    Handler_1400E50E0 pHandler = g_0000000141569FD0[nEvent];
    if (pHandler)
        pHandler();
}
