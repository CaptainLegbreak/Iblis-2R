// DrlgRoom.cpp: whether the room has either of the flags 0x30000 (+0x50), verifying the room.
#include "D2Assert.h"

// A verification that does not return: the record says "Verification Failed", the function goes on.
#define D2_VERIFY_NORETURN(expr) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" }; \
        return D2_ReportAssert(&site); }()) __debugbreak(); } } while (0)

struct sub_0000000140361100_Room
{
    char _unk0x00[0x50];
    unsigned int dwFlags;                            // +0x50
};

// 0x0000000140361100
int sub_0000000140361100(sub_0000000140361100_Room* pRoom)
{
#line 792 "D2Common\\src\\Drlg\\DrlgRoom.cpp"
    D2_VERIFY_NORETURN(pRoom);
    return (pRoom->dwFlags & 0x30000) != 0;
}
