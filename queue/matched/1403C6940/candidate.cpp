#include <cstdint>

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
bool sub_000000014031C8C0(void* pUnit, void* pArg);   // 0x000000014031C8C0
// iblis: differs the unit and argument are passed and the byte result is tested; the other declaration was generated from a tail call
void sub_000000014031CD70(void* pUnit, void* pArg);   // 0x000000014031CD70
// iblis: differs the unit and argument are passed through; the other declaration was generated from a tail call

struct sub_00000001403C6940_Unit
{
    char aUnk00[0x106];
    unsigned char nType;   // 0x106
};

// 0x00000001403C6940
int sub_00000001403C6940(sub_00000001403C6940_Unit* pUnit, void* pArg, int nId)
{
    if (!((void*)sub_000000014006CD90(pUnit->nType, nId)))
        return 0;
    if (!sub_000000014031C8C0(pUnit, pArg))
        return 0;
    sub_000000014031CD70(pUnit, pArg);
    return 1;
}
