extern "C" int __GSHandlerCheck(void*, void*, void*, void*); // 0x14156EC14
extern "C" unsigned __int64 __security_cookie; // 0x14198B178
extern "C" void __security_check_cookie(unsigned __int64); // 0x14156DEB0
struct Game;
struct Quest {
    int id;
    Game* game;
    unsigned char reserved[4];
    unsigned char state;
};
extern const char stateFormat[]; // 0x1417325D0
extern int questDebug; // 0x141D70684
void FormatState(char*, const char*, ...); // 0x1400A3B10
void LogQuest(Game*, const char*, int, int); // 0x14033F500
extern "C" unsigned __int64 strlen(const char*);
#pragma intrinsic(strlen)

// 0x140367AF0
void QUESTS_StateDebug(Quest* quest, int state)
{
    char message[128];
    quest->state = static_cast<unsigned char>(state);
    FormatState(message, stateFormat, state);
    if (questDebug)
        LogQuest(quest->game, message, static_cast<int>(strlen(message)), 4);
}
