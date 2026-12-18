// Clients.cpp: bit 5 of the client's flag byte at +0x4E0, asserting the client. Written from the disassembly.
#include "D2Assert.h"

struct D2ClientStrc
{
    char _unk0x000[0x4E0];
    unsigned char nFlags4E0;                         // +0x4E0
};

// 0x00000001404852E0
int sub_00000001404852E0(D2ClientStrc* pClient)
{
#line 2519 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pClient);
    return (pClient->nFlags4E0 >> 5) & 1;
}
