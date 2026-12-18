// 0x0000000140485210  D2Game\src\Game\Clients.cpp
// Written from the D2R disassembly (the Codex pairing by assert line was not this function).
#include "D2Assert.h"

struct D2ClientStrc
{
    char pad0x000[0x288];
    void* p288;                 // +0x288
    char pad0x290[0x4E0 - 0x290];
    unsigned int dwFlags;       // +0x4E0
};

// 0x0000000140485210
int sub_0000000140485210_HasFlag10AndData(D2ClientStrc* ptClient)
{
#line 2491 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(ptClient);

    if ((ptClient->dwFlags & 0x10) && ptClient->p288)
    {
        return 1;
    }

    return 0;
}
