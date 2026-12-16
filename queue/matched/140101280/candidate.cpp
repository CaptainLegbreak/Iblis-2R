// 0x0000000140101280: marks the event in byte 1 of the packet as seen and runs its handler from the table, if any.
#include "D2Assert.h"

struct Packet_140101280
{
    unsigned char nUnk00;
    unsigned char nEvent;                   // 0x01
};

typedef void (*Handler_140101280)();
extern unsigned int g_0000000141ED4988;   // 0x0000000141ED4988
extern Handler_140101280 g_000000014160FE40[];   // 0x000000014160FE40

// 0x0000000140101280
void sub_0000000140101280(Packet_140101280* pPacket)
{
    unsigned int nEvent = pPacket->nEvent;
    D2_ASSERT(nEvent < 32);
    D2_ASSERT(nEvent < 20);
    g_0000000141ED4988 |= 1 << nEvent;
    Handler_140101280 pHandler = g_000000014160FE40[nEvent];
    if (pHandler)
        pHandler();
}
