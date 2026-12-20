// Tears down the two pairs of owned panels: each one unregisters from the game's registry, then is deleted.
struct Object_88BA30;
Object_88BA30* sub_000000014088BA30(Object_88BA30* p, unsigned int flags);   // 0x000000014088BA30

struct Owner_99CB80
{
    void sub_000000014099CB80(void* context);   // 0x000000014099CB80
};

struct Game_00000001408751A0
{
    char pad0000[0x348];
    char aRegistryContext[0x10];                    // 0x0348  passed to the panels on teardown
};

struct Screen_00000001408751A0
{
    char pad000000[0x2DB8];
    Game_00000001408751A0* pGame;                   // 0x002DB8
    char pad002DC0[0x1267B0 - 0x2DC0];
    Object_88BA30* aFirst[2];                       // 0x1267B0
    Object_88BA30* aSecond[2];                      // 0x1267C0
};

// 0x00000001408751A0
void sub_00000001408751A0(Screen_00000001408751A0* pThis)
{
    for (Object_88BA30*& pPanel : pThis->aFirst)
    {
        reinterpret_cast<Owner_99CB80*>(pPanel)->sub_000000014099CB80(pThis->pGame->aRegistryContext);
        Object_88BA30* pOld = pPanel;
        pPanel = nullptr;
        if (pOld)
            sub_000000014088BA30(pOld, 1);
    }
    for (Object_88BA30*& pPanel : pThis->aSecond)
    {
        reinterpret_cast<Owner_99CB80*>(pPanel)->sub_000000014099CB80(pThis->pGame->aRegistryContext);
        Object_88BA30* pOld = pPanel;
        pPanel = nullptr;
        if (pOld)
            sub_000000014088BA30(pOld, 1);
    }
}
