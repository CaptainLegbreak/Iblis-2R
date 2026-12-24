#include "D2Assert.h"

typedef void (*Handler_1400CF390)(void* pContext, unsigned char* pType);
struct HandlerEntry_1400CF390
{
    Handler_1400CF390 pfnHandler;   // 0x00
    unsigned char pad08[0x10 - 0x08];
    int nFirstEvent;                // 0x10
    int nSecondEvent;               // 0x14
    unsigned char pad18[0x20 - 0x18];
};
extern const HandlerEntry_1400CF390 g_0000000141569910[];   // 0x0000000141569910

struct Unit
{
    char pad00[0xC];
    int mode;                      // 0x0C
};
void sub_00000001400CB260(Unit* u, int unused, int id);   // 0x00000001400CB260
void sub_00000001400CAD10(void*, int, int, int, int, int, int);   // 0x00000001400CAD10

// Handler for a message type: for each of the type's two events (when set), runs it on the unit and, when the unit
// is absent or in mode 0, queues it as well.
// 0x00000001400CF2B0
void sub_00000001400CF2B0(Unit* pUnit, unsigned char* pType)
{
    unsigned int nType = *pType;
    D2_ASSERT(nType < 0x17);
    if (g_0000000141569910[nType].nFirstEvent != -1)
    {
        sub_00000001400CB260(pUnit, 0, g_0000000141569910[nType].nFirstEvent);
        if (!pUnit || pUnit->mode == 0)
            sub_00000001400CAD10(pUnit, g_0000000141569910[nType].nFirstEvent, 3, 0, 0, 0, 0);
    }
    if (g_0000000141569910[nType].nSecondEvent != -1)
    {
        sub_00000001400CB260(pUnit, 0, g_0000000141569910[nType].nSecondEvent);
        if (!pUnit || pUnit->mode == 0)
            sub_00000001400CAD10(pUnit, g_0000000141569910[nType].nSecondEvent, 3, 0, 0, 0, 0);
    }
}
