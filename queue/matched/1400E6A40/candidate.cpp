#include "D2Assert.h"

typedef void (*Handler_1400E6A40)(void* pContext, unsigned char* pType);
struct HandlerEntry_1400E6A40
{
    Handler_1400E6A40 pfnHandler;   // 0x00
    unsigned char pad08[0x20 - 0x08];
};

struct D2UnitStrc;
void* sub_0000000140280E20(D2UnitStrc* pUnit);   // 0x0000000140280E20
extern const HandlerEntry_1400E6A40 g_0000000141607820[];   // 0x0000000141607820

// 0x00000001400E6A40
void sub_00000001400E6A40(void* pContext)
{
    unsigned char* pType = ((unsigned char*)sub_0000000140280E20((D2UnitStrc*)pContext));
    D2_ASSERT(pType);
    unsigned char nType = *pType;
    D2_ASSERT(nType < 0x17);
    Handler_1400E6A40 pfnHandler = g_0000000141607820[nType].pfnHandler;
    if (pfnHandler)
        pfnHandler(pContext, pType);
}
