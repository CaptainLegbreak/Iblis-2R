#include "D2Assert.h"

typedef void (*Handler_1400E6A40)(void* pContext, unsigned char* pType);
struct HandlerEntry_1400E6A40
{
    Handler_1400E6A40 pfnHandler;   // 0x00
    unsigned char pad08[0x10 - 0x08];
    int nFirstEvent;                // 0x10
    int nSecondEvent;               // 0x14
    unsigned char pad18[0x20 - 0x18];
};
extern const HandlerEntry_1400E6A40 g_0000000141607820[];   // 0x0000000141607820

struct Unit
{
    char pad00[0xC];
    int mode;                      // 0x0C
};
void sub_00000001400E28D0(Unit* u, int unused, int id);   // 0x00000001400E28D0
void sub_00000001400E2380(void*, int, int, int, int, int, int);   // 0x00000001400E2380

// Handler for a message type: for each of the type's two events (when set), runs it on the unit and, when the unit
// is absent or in mode 0, queues it as well.
// 0x00000001400E6960
void sub_00000001400E6960(Unit* pUnit, unsigned char* pType)
{
    unsigned int nType = *pType;
    D2_ASSERT(nType < 0x17);
    if (g_0000000141607820[nType].nFirstEvent != -1)
    {
        sub_00000001400E28D0(pUnit, 0, g_0000000141607820[nType].nFirstEvent);
        if (!pUnit || pUnit->mode == 0)
            sub_00000001400E2380(pUnit, g_0000000141607820[nType].nFirstEvent, 3, 0, 0, 0, 0);
    }
    if (g_0000000141607820[nType].nSecondEvent != -1)
    {
        sub_00000001400E28D0(pUnit, 0, g_0000000141607820[nType].nSecondEvent);
        if (!pUnit || pUnit->mode == 0)
            sub_00000001400E2380(pUnit, g_0000000141607820[nType].nSecondEvent, 3, 0, 0, 0, 0);
    }
}
