// 0x0000000140485140  D2Game\src\Game\Clients.cpp
// Written from the D2R disassembly (the Codex pairing by assert line was not this function).
#include "D2Assert.h"

struct D2ClientStrc
{
    char pad0x000[0x980];
    void* p980;                 // +0x980
    unsigned char n988;         // +0x988
};

// 0x0000000140485140
void sub_0000000140485140_GetData980(D2ClientStrc* ptClient, void** ppOut, unsigned char* pOut)
{
#line 2931 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(ptClient);

    *ppOut = ptClient->p980;
    *pOut = ptClient->n988;
}
