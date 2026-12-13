#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc {
    unsigned char* pBuffer;
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc*, D2UnitStrc*); // 0x14030DF30
void sub_0000000140367660(D2GameStrc*, D2UnitStrc*, unsigned char); // 0x140367660

// 0x14043C3D0
int VisitPlayer(D2GameStrc* game, D2UnitStrc* player, void*)
{
    D2BitBufferStrc* flags = sub_000000014030DF30(game, player);
    D2_ASSERT(flags);
    unsigned char* bits = flags->pBuffer;
    if (!(bits[40] & 1) && !(bits[41] & 128) ||
        (bits[41] & 32) || (bits[41] & 64))
        sub_0000000140367660(game, player, 18);
    return 0;
}
