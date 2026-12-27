struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

struct D2UnitStrc
{
    int type;                               // 0x00
    int classId;                            // 0x04
};

// What each NPC offers in its menu.
struct D2NpcMenuRowStrc
{
    short nNpcId;                           // 0x00
    char _unk0x02[0x3E];
    bool bHasMenu;                          // 0x40
    char _unk0x41[7];
};

// Rows, how many of them, and room for how many.
struct D2NpcMenuTable
{
    D2NpcMenuRowStrc* pRows;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
    size_t size() const { return nCount; }
};
extern D2NpcMenuTable g_0000000141D25618;   // 0x0000000141D25618


// The state of the talk with an NPC. Blizzard's own name for it is in an assert of the Debug build.
struct D2NpcMenuStateStrc
{
    bool bTalking;                          // 0x00
    int nActive;                            // 0x04
    unsigned short nText;                   // 0x08
    unsigned short nNextText;               // 0x0A
    unsigned short nPlayedText;             // 0x0C
    char _unk0x0E[0xBC - 0x0E];
    int nNpcId;                             // 0xBC
    int bHasNpc;                            // 0xC0
    unsigned short nNpcClass;               // 0xC4
    char _unk0xC6[0x150 - 0xC6];
    unsigned short aHeardTexts[10];         // 0x150
    unsigned short nHeardTexts;             // 0x164
};
extern D2NpcMenuStateStrc UIState;   // 0x0000000141DEBC30

unsigned short NPCMENU_GetFreeStringId(unsigned short nId);   // 0x0000000140143C60
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_0000000140115DC0(Unit* pUnit, unsigned short nMenu, void (*pfnCallback)());   // 0x0000000140115DC0
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
bool sub_0000000140143EB0(unsigned short nId);   // 0x0000000140143EB0
void NPCMENU_OpenNpcInteract(Unit* pNpc, int nArg2);   // 0x0000000140148EC0
void sub_000000014014DB10(int nNpcId);   // 0x000000014014DB10
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
void sub_00000001401486E0();   // 0x00000001401486E0

// The packet that tells the server which of an NPC's texts was heard.
struct D2NpcTextPacketStrc
{
    unsigned char nId;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned short nText;                   // 0x02
    int nNpcId;                             // 0x04
};

// The helpers defined inline have no call here: the link inlined them.
// The monster the player is talking to.
__forceinline Unit* NPCMENU_GetNpc()
{
    if (UIState.bHasNpc != 0)
        return CLIENT_FindUnit(UIState.nNpcId, 1);
    return nullptr;
}

inline int NPCMENU_GetRowIndex(Unit* pNpc)
{
    if (!pNpc)
        return -1;
    const int nClassId = ((D2UnitStrc*)pNpc)->classId;
    for (int i = 0, nCount = (int)g_0000000141D25618.size(); i < nCount; ++i)
    {
        if (g_0000000141D25618.pRows[i].nNpcId == (short)nClassId)
            return i;
    }
    return 0;
}

inline void NPCMENU_AddHeardText(unsigned short nText)
{
    if (UIState.nHeardTexts < 9u)
    {
        UIState.aHeardTexts[UIState.nHeardTexts] = nText;
        ++UIState.nHeardTexts;
    }
}

inline void NPCMENU_SendHeardText(int nNpcId, int nArg2, unsigned short nText)
{
    D2NpcTextPacketStrc tPacket;
    tPacket.nId = 0x31;
    tPacket.n01 = (unsigned char)nArg2;
    tPacket.nText = nText;
    tPacket.nNpcId = nNpcId;
    sub_0000000140120D50(&tPacket, 8);
}

inline void NPCMENU_SetActive(int nActive)
{
    UIState.nActive = nActive;
}

__forceinline void NPCMENU_Close()
{
    NPCMENU_SetActive(0);
    sub_000000014014DB10(UIState.nNpcId);
    sub_00000001400909B0(8, 0);
}

// Called when an NPC's text ends or is broken off: goes on with the next text, opens the menu, or closes the talk.
// 0x0000000140143F20
bool NPCMENU_NpcTextCallback(int nUnused, int nArg2, int nArg3)
{
    unsigned short nText = UIState.nText;
    UIState.nNextText = NPCMENU_GetFreeStringId(nText);
    if (nText == 593)
    {
        SOUNDINST_PlaySound(241, nullptr, nullptr, nullptr, false);
        nText = UIState.nText;
    }
    if (nText == 538)
        SOUNDINST_PlaySound(237, nullptr, nullptr, nullptr, false);
    if (UIState.bTalking == true)
    {
        if (UIState.nNextText != 0xFFFF && NPCMENU_GetNpc())
        {
            UIState.nPlayedText = UIState.nNextText;
            nText = UIState.nPlayedText;
            sub_0000000140115DC0(NPCMENU_GetNpc(), nText, (void (*)())NPCMENU_NpcTextCallback);
            NPCMENU_AddHeardText(UIState.nPlayedText);
            UIState.nText = UIState.nPlayedText;
            NPCMENU_SendHeardText(UIState.nNpcId, 1, UIState.nText);
            UIState.nNextText = NPCMENU_GetFreeStringId(UIState.nPlayedText);
            return true;
        }
        else
        {
            UIState.bTalking = false;
            const int nRow = NPCMENU_GetRowIndex(NPCMENU_GetNpc());
            if ((!nArg2 || !nArg3) && !sub_0000000140143EB0(UIState.nNpcClass) && nRow >= 0 && NPCMENU_GetNpc()
                && nRow < (int)g_0000000141D25618.size() && g_0000000141D25618.pRows[nRow].bHasMenu)
            {
                NPCMENU_SetActive(1);
                if (NPCMENU_GetNpc())
                {
                    NPCMENU_OpenNpcInteract(NPCMENU_GetNpc(), 1);
                }
                else
                {
                    NPCMENU_Close();
                    return false;
                }
                return true;
            }
            else
            {
                NPCMENU_Close();
                return false;
            }
        }
    }
    UIState.bTalking = false;
    UIState.nText = 0xFFFF;
    sub_00000001401486E0();
    return false;
}
