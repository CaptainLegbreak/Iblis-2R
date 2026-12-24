#include <cstdint>

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
bool sub_00000001402D2E50(void* pUnit, void* pArg);   // 0x00000001402D2E50
// iblis: differs the unit and argument are passed and the byte result is tested; the other declaration was generated from a tail call
void sub_00000001402D3300(void* pUnit, void* pArg);   // 0x00000001402D3300
// iblis: differs the unit and argument are passed through; the other declaration was generated from a tail call

struct sub_000000014037ACA0_Unit
{
    char aUnk00[0x106];
    unsigned char nType;   // 0x106
};

// 0x000000014037ACA0
int sub_000000014037ACA0(sub_000000014037ACA0_Unit* pUnit, void* pArg, int nId)
{
    if (!((void*)sub_0000000140067390(pUnit->nType, nId)))
        return 0;
    if (!sub_00000001402D2E50(pUnit, pArg))
        return 0;
    sub_00000001402D3300(pUnit, pArg);
    return 1;
}
