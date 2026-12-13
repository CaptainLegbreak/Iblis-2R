struct Unit;
void sub_0000000140286E80(void* pSource, Unit* pTarget);   // 0x0000000140286E80
void sub_000000014015F290(Unit*); // 0x14015F290
void sub_000000014027F320(Unit*, int); // 0x14027F320
Unit* sub_0000000140073B10(int); // 0x140073B10
void sub_00000001400BE470(Unit* pPlayer);   // 0x00000001400BE470
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Source_14016D370
{
    unsigned int dwMagic;   // 0x00, 0x01020304 when valid
    char aUnk04[0x3C];
    Unit* pUnit;            // 0x40
};

inline Unit* GetUnit_14016D370(Source_14016D370* pSource)
{
    Unit* pUnit;
    if (!pSource)
        pUnit = nullptr;
    else if (pSource->dwMagic != 0x01020304)
        pUnit = nullptr;
    else
        pUnit = pSource->pUnit;
    return pUnit;
}

// 0x000000014016D370
void sub_000000014016D370(Source_14016D370* pSource, Unit* pTarget)
{
    if (pTarget)
    {
        sub_0000000140286E80(pSource, pTarget);
        sub_000000014015F290(GetUnit_14016D370(pSource));
        sub_000000014027F320(pTarget, 4);
    }
    sub_00000001400BE470(sub_0000000140073B10(g_PlayerIndex));
}
