// Releases the held skills of a hot-key entry: with no slot bound and the player neither using a skill state nor in
// an attack mode, both hands; with a slot bound, the hand that slot is for. Returns whether both were released.
struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50
    char aData[0x1C];
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0
extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
int sub_0000000140122F80();   // 0x0000000140122F80

struct sub_00000001400BFC70_Handle
{
    int nId;          // 0x00
    bool bActive;     // 0x04
};
void sub_00000001400BFC70(void* pThis, sub_00000001400BFC70_Handle* pHandle, int* pInstance, bool bFlag);   // 0x00000001400BFC70

struct SkillSlot_1400BFB10
{
    int nSkillId;       // 0x00
    int nOwner;         // 0x04
    bool bLeft;         // 0x08
};

inline const SkillSlot_1400BFB10* GetSlot_1400BFB10(int nSlot)
{
    const Object_140122F50* pEntry = g_0000000141DCF25F ? &g_0000000141D23270[sub_0000000140122F80() + nSlot] : &g_0000000141D230B0[nSlot];
    return (const SkillSlot_1400BFB10*)pEntry->aData;
}

struct PlayerData_1400BFB10
{
    char pad000[0x1C8];
    int n1C8;                       // 0x1C8
};
struct Player_1400BFB10
{
    int nType;                      // 0x00
    int nClass;                     // 0x04
    int nId;                        // 0x08
    int nMode;                      // 0x0C
    PlayerData_1400BFB10* pPlayerData;   // 0x10
};
Player_1400BFB10* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs the unit viewed only through its type, mode and player data

struct HotKey_1400BFB10
{
    int nSlot;                                  // 0x00
    char pad04[0x0C];
    sub_00000001400BFC70_Handle tLeft;          // 0x10
    sub_00000001400BFC70_Handle tRight;         // 0x18
    int nLeftInstance;                          // 0x20
    int nRightInstance;                         // 0x24
    char pad28[0xB8 - 0x28];
};
struct Owner_1400BFB10
{
    char pad000[0xD44];
    HotKey_1400BFB10 aHotKeys[1];               // 0xD44
};

inline bool IsAttackMode_1400BFB10(Player_1400BFB10* pUnit)
{
    if (!pUnit)
        return false;
    switch (pUnit->nMode)
    {
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 18:
        return true;
    }
    return false;
}

// 0x00000001400BFB10
bool sub_00000001400BFB10(Owner_1400BFB10* pThis, unsigned int nIndex)
{
    Player_1400BFB10* pUnit = sub_000000014006B290(nIndex);
    HotKey_1400BFB10* pHotKey = &pThis->aHotKeys[nIndex];
    int nSlot = pHotKey->nSlot;
    int nState = 0;
    if (pUnit && pUnit->nType == 0)
        nState = pUnit->pPlayerData ? pUnit->pPlayerData->n1C8 : 0;
    bool bAttacking = IsAttackMode_1400BFB10(pUnit);

    bool bBoth = false;
    bool bLeft = false;
    if (nSlot == -1)
    {
        if (nState != 0 || bAttacking)
            return false;
        bBoth = true;
    }
    else
    {
        bLeft = GetSlot_1400BFB10(nSlot)->bLeft;
    }
    if (bBoth || !bLeft)
        sub_00000001400BFC70(pThis, &pHotKey->tLeft, &pHotKey->nLeftInstance, true);
    if (bBoth || bLeft)
        sub_00000001400BFC70(pThis, &pHotKey->tRight, &pHotKey->nRightInstance, false);
    return bBoth;
}
