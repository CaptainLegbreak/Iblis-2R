#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80

// 0x00000001403EBD60
int sub_00000001403EBD60(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = ((D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer));
    D2_ASSERT(pQuestFlags);

    uint8_t* pRecord = pQuestFlags->pBuffer;
    uint8_t nFlags = pRecord[0x22];
    if (nFlags & 1)
        return 0;
    if (nFlags & 2)
        return 0;
    pRecord[0x23] |= 0x40;
    return 0;
}
