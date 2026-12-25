#include "D2Assert.h"

struct D2QuestRecordStrc
{
    unsigned char* pBits;                   // 0x00
};
extern D2QuestRecordStrc* g_0000000141DEBD08;   // 0x0000000141DEBD08
extern int g_dwBitMasks[];   // 0x0000000141578EC0
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

#pragma pack(push, 1)
// A client command: a header byte and one word.
struct Command_140C3D4F0
{
    unsigned char nHeader;
    unsigned short nValue;
};
#pragma pack(pop)

struct QuestSlot_140C3D4F0
{
    int nState;                             // 0x000
    int nQuest;                             // 0x004
    char pad008[0x13C - 0x008];
};
struct QuestPanel_140C3D4F0
{
    char pad000[0x3A4];
    QuestSlot_140C3D4F0 aSlots[6];          // 0x3A4
};

inline void BITMANIP_SetBitState(unsigned char* pBits, long long nBit) { pBits[nBit >> 3] |= g_dwBitMasks[nBit & 7]; }
inline void QUESTRECORD_SetQuestState(D2QuestRecordStrc* pRecord, int nQuest, int nState)
{
    D2_ASSERT(pRecord);
    unsigned char* pBits = pRecord->pBits;
    const long long nBit = static_cast<long long>(nQuest * 16) + nState;
    pBits[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline void CLIENT_SendCommand(unsigned char nHeader, unsigned short nValue)
{
    Command_140C3D4F0 tCommand;
    tCommand.nHeader = nHeader;
    tCommand.nValue = nValue;
    sub_0000000140120D50(&tCommand, sizeof(tCommand));
}

// Marks the quests of the panel's idle slots as seen and tells the server so.
// 0x0000000140C3D4F0
void sub_0000000140C3D4F0(QuestPanel_140C3D4F0* pPanel)
{
    for (int i = 0; i < 6; ++i)
    {
        QuestSlot_140C3D4F0& tSlot = pPanel->aSlots[i];
        if (tSlot.nState == 0 && tSlot.nQuest != 0)
        {
            QUESTRECORD_SetQuestState(g_0000000141DEBD08, tSlot.nQuest, 12);
            CLIENT_SendCommand(0x4C, static_cast<unsigned short>(tSlot.nQuest));
        }
    }
}
