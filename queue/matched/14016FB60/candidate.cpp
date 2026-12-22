struct Unit;
struct Header_14016FB60
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x3C];
    Unit* pObject;                          // 0x40
};

extern int g_PlayerIndex; // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId); // 0x0000000140073B10
void* GetPlayerData(Unit*); // 0x14027D6D0
struct sub_0000000140226610_Target;
bool sub_00000001401A3C90(sub_0000000140226610_Target* pTarget);   // 0x00000001401A3C90

inline Unit* GetObject_14016FB60(Unit* pPlayer)
{
    Header_14016FB60* pHeader = static_cast<Header_14016FB60*>(GetPlayerData(pPlayer));
    if (!pHeader)
        return nullptr;
    if (pHeader->nMagic != 0x1020304)
        return nullptr;
    return pHeader->pObject;
}

// 0x000000014016FB60
bool sub_000000014016FB60()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    Unit* pObject = pPlayer ? GetObject_14016FB60(pPlayer) : nullptr;
    if (pObject)
        sub_00000001401A3C90((sub_0000000140226610_Target*)pObject);
    return pObject != nullptr;
}
