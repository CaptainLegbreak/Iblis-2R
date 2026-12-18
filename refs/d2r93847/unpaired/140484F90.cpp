// Clients.cpp: the address of the client's member at +0x2C, asserting the client.
#include "D2Assert.h"

struct D2ClientStrc
{
    char _unk0x00[0x2C];
    char sz2C[1];                                    // +0x2C
};

// 0x0000000140484F90
char* sub_0000000140484F90(D2ClientStrc* pClient)
{
#line 2343 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pClient);
    return pClient->sz2C;
}
