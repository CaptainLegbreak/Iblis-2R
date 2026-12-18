// 0x0000000140AB2EA0  PopcornFX: returns the object when the handler at 0x1434CE398 knows it, else null
// D2R-only (PopcornFX runtime, hbo_handler): a checked cast through the global handler's lookup 0x140A73740.

struct PopcornFXObject140AB2EA0;
struct PopcornFXHandler140AB2EA0;

extern PopcornFXHandler140AB2EA0* g_00000001434CE398;   // 0x00000001434CE398
bool sub_0000000140A73740(PopcornFXHandler140AB2EA0* pHandler, PopcornFXObject140AB2EA0* pObject);   // 0x0000000140A73740

// 0x0000000140AB2EA0
PopcornFXObject140AB2EA0* sub_0000000140AB2EA0(PopcornFXObject140AB2EA0* pObject)
{
    if (pObject && sub_0000000140A73740(g_00000001434CE398, pObject))
    {
        return pObject;
    }
    return nullptr;
}
