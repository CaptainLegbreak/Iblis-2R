struct Unit;
struct Header_140141620
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x3C];
    Unit* pObject;                          // 0x40
};

extern int g_PlayerIndex; // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId); // 0x000000014006B290
void* GetPlayerData(Unit*); // 0x140236970
struct sub_0000000140226610_Target;
bool sub_0000000140166540(sub_0000000140226610_Target* pTarget);   // 0x0000000140166540

inline Unit* GetObject_140141620(Unit* pPlayer)
{
    Header_140141620* pHeader = static_cast<Header_140141620*>(GetPlayerData(pPlayer));
    if (!pHeader)
        return nullptr;
    if (pHeader->nMagic != 0x1020304)
        return nullptr;
    return pHeader->pObject;
}

// 0x0000000140141620
bool sub_0000000140141620()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    Unit* pObject = pPlayer ? GetObject_140141620(pPlayer) : nullptr;
    if (pObject)
        sub_0000000140166540((sub_0000000140226610_Target*)pObject);
    return pObject != nullptr;
}
