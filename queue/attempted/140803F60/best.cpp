// Tears down the two pairs of owned panels: each one unregisters from the game's registry, then is deleted.
struct Object_88BA30;
Object_88BA30* sub_000000014081A630(Object_88BA30* p, unsigned int flags);   // 0x000000014081A630

struct Owner_99CB80
{
    void sub_0000000140929F40(void* context);   // 0x0000000140929F40
};

struct Game_0000000140803F60
{
    char pad0000[0x348];
    char aRegistryContext[0x10];                    // 0x0348  passed to the panels on teardown
};

struct Screen_0000000140803F60
{
    char pad000000[0x2DB8];
    Game_0000000140803F60* pGame;                   // 0x002DB8
    char pad002DC0[0x1267B0 - 0x2DC0];
    Object_88BA30* aFirst[2];                       // 0x1267B0
    Object_88BA30* aSecond[2];                      // 0x1267C0
};

// 0x0000000140803F60
void sub_0000000140803F60(Screen_0000000140803F60* pThis)
{
    for (Object_88BA30*& pPanel : pThis->aFirst)
    {
        reinterpret_cast<Owner_99CB80*>(pPanel)->sub_0000000140929F40(pThis->pGame->aRegistryContext);
        Object_88BA30* pOld = pPanel;
        pPanel = nullptr;
        if (pOld)
            sub_000000014081A630(pOld, 1);
    }
    for (Object_88BA30*& pPanel : pThis->aSecond)
    {
        reinterpret_cast<Owner_99CB80*>(pPanel)->sub_0000000140929F40(pThis->pGame->aRegistryContext);
        Object_88BA30* pOld = pPanel;
        pPanel = nullptr;
        if (pOld)
            sub_000000014081A630(pOld, 1);
    }
}
