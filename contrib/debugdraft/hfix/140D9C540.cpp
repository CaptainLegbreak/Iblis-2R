// Runs a game's quest timers for a frame, and the things a tester turned on.
struct D2ClientStrc;
struct UNIT;
// iblis: std:c++17
#include <cstring>
extern unsigned char g_0000000149EAA348;   // 0x0000000149EAA348
extern unsigned char g_0000000149EAA349;   // 0x0000000149EAA349
extern unsigned char g_0000000149EAA34A;   // 0x0000000149EAA34A
extern unsigned char g_0000000149EAA34B;   // 0x0000000149EAA34B
// iblis: differs the records it takes are written out in this unit
extern int g_0000000149EAA34C;   // 0x0000000149EAA34C
extern int g_0000000149EAA360;   // 0x0000000149EAA360
struct D2QuestTimerStrc
{
    bool (*pfnTimer)(void*, void*);         // 0x00
    void* pQuest;                           // 0x08
    unsigned int nExpireTick;               // 0x10
    int nDelay;                             // 0x14
    D2QuestTimerStrc* pNext;                // 0x18
};
struct D2QuestHeadStrc
{
    char _unk0x000[0x8];
    int bExecuting;                         // 0x008
    char _unk0x00C[0xC];
    D2QuestTimerStrc* pTimers;              // 0x018
    unsigned int nTick;                     // 0x020
};
struct D2GameStrc
{
    char _unk0x000[0x21D8];
    D2QuestHeadStrc* pQuestHead;            // 0x21D8
};
struct D2AllocatorStrc
{
    void Free(void* pMemory);   // 0x0000000140DA4F70
};
D2AllocatorStrc* sub_0000000141A00380();   // 0x0000000141A00380
// iblis: differs the records it takes are written out in this unit

void sub_0000000140DA1C40(void*);   // 0x0000000140DA1C40
UNIT* SUNIT_GetServerUnit(D2GameStrc*, int, int);   // 0x0000000140C99C80
// iblis: differs the records it takes are written out in this unit
void sub_0000000140DA1CA0(void*, int, int);   // 0x0000000140DA1CA0
D2ClientStrc* UnitGetClient(UNIT*);   // 0x0000000140C99910
int UnitGetIdEx(UNIT*, const char*, int);   // 0x00000001409F3D30
void* sub_00000001403BE0C0(void*, const char*);   // 0x00000001403BE0C0
// iblis: differs the records it takes are written out in this unit
void sub_0000000140CCB9F0(void*, void*, unsigned long long, int);   // 0x0000000140CCB9F0
// iblis: differs the records it takes are written out in this unit
int PLAYER_DropGold(void*, void*, int, unsigned int);   // 0x0000000140BE2220
// iblis: differs the records it takes are written out in this unit

// 0x0000000140D9C540
void QUESTS_RunTimers(D2GameStrc* ptGame)
{
    if (g_0000000149EAA34B == 1)
    {
        ++g_0000000149EAA34C;
        if (g_0000000149EAA34C == 5)
        {
            sub_0000000140DA1C40(ptGame);
            g_0000000149EAA34C = 0;
            g_0000000149EAA34B = 0;
        }
    }
    if (g_0000000149EAA349)
    {
        ++g_0000000149EAA34C;
        if (g_0000000149EAA34C % 10)
        {
            UNIT* hPlayer = SUNIT_GetServerUnit(ptGame, 0, 0);
            g_0000000149EAA349 = 1;
            int nMessage = 5;
            nMessage += g_0000000149EAA360;
            ++g_0000000149EAA360;
            if (g_0000000149EAA360 > 7)
                g_0000000149EAA360 = 0;
#line 909 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
            sub_0000000140DA1CA0(UnitGetClient(hPlayer), UnitGetIdEx(hPlayer, __FILE__, __LINE__), nMessage);
        }
    }
    if (g_0000000149EAA34A)
    {
        ++g_0000000149EAA34C;
        if (g_0000000149EAA34C % 2)
            return;
        char szMessage[256];
        sub_00000001403BE0C0(szMessage, "the quick brown fox jumped over the lazy dog.");
        size_t nLength = strlen(szMessage);
        for (size_t i = nLength - 1; i < 256; ++i)
        {
            szMessage[i] = i % 10 + '0';
            if (i % 10 == 0)
                szMessage[i] = ' ';
            if (i % 25 == 0)
                szMessage[i] = 'z';
            if (i % 100 == 0)   // worked out, and nothing done with it
            {
            }
        }
        szMessage[253] = 'x';
        szMessage[254] = 'y';
        szMessage[255] = 0;
        sub_0000000140CCB9F0(ptGame, szMessage, strlen(szMessage), 4);
    }
    if (g_0000000149EAA348)
    {
        ++g_0000000149EAA34C;
        if (g_0000000149EAA34C % 10)
        {
            UNIT* hPlayer = SUNIT_GetServerUnit(ptGame, 0, 0);
            if (hPlayer)
                PLAYER_DropGold(ptGame, hPlayer, 0, 1);
        }
    }
    D2QuestHeadStrc* pQuestHead = ptGame->pQuestHead;
    if (pQuestHead)
    {
        ++pQuestHead->nTick;
        D2QuestTimerStrc* pTimer;
        if (pQuestHead->nTick == -1)
        {
            pTimer = pQuestHead->pTimers;
            while (pTimer)
            {
                pTimer->nExpireTick = -1 - pTimer->nExpireTick;
                pTimer = pTimer->pNext;
            }
        }
        pQuestHead->bExecuting = 1;
        D2QuestTimerStrc* pPrevious = nullptr;
        pTimer = pQuestHead->pTimers;
        while (pTimer)
        {
            D2QuestTimerStrc* pNext = pTimer->pNext;
            if (pTimer->nExpireTick < pQuestHead->nTick)
            {
                bool bDone = pTimer->pfnTimer(ptGame, pTimer->pQuest);
                if (bDone == true)
                {
                    if (!pPrevious)
                    {
                        pQuestHead->pTimers = pTimer->pNext;
                        sub_0000000141A00380()->Free(pTimer);
                        pTimer = nullptr;
                    }
                    else
                    {
                        pPrevious->pNext = pTimer->pNext;
                        sub_0000000141A00380()->Free(pTimer);
                        pTimer = pPrevious;
                    }
                }
                else
                {
                    pTimer->nExpireTick = pQuestHead->nTick + pTimer->nDelay;
                }
            }
            pPrevious = pTimer;
            pTimer = pNext;
        }
        pQuestHead->bExecuting = 0;
    }
}
