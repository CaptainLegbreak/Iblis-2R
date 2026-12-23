// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411D92D0
{
    virtual ~Deletable_00000001411D92D0();
};

extern Deletable_00000001411D92D0* g_0000000141E0FC80;   // 0x0000000141E0FC80
extern Deletable_00000001411D92D0* AddRecentPlayersOptions_reflection_;   // 0x0000000141F66BA0
extern Deletable_00000001411D92D0* g_0000000141E0FC60;   // 0x0000000141E0FC60
extern Deletable_00000001411D92D0* RecentPlayerOptions_reflection_;   // 0x0000000141F66B90
extern Deletable_00000001411D92D0* g_0000000141E0FC58;   // 0x0000000141E0FC58
extern Deletable_00000001411D92D0* ClearRecentPlayersOptions_reflection_;   // 0x0000000141F66B68
extern Deletable_00000001411D92D0* g_0000000141E0FC78;   // 0x0000000141E0FC78
extern Deletable_00000001411D92D0* RecentPlayerRemovedAssignment_reflection_;   // 0x0000000141F66B50
extern Deletable_00000001411D92D0* g_0000000141E0FC68;   // 0x0000000141E0FC68
extern Deletable_00000001411D92D0* RecentPlayer_reflection_;   // 0x0000000141F66B78
extern Deletable_00000001411D92D0* g_0000000141E0FC70;   // 0x0000000141E0FC70
extern Deletable_00000001411D92D0* RecentPlayersState_reflection_;   // 0x0000000141F66BA8

// 0x00000001411D92D0
void sub_00000001411D92D0()
{
    delete g_0000000141E0FC80;
    delete AddRecentPlayersOptions_reflection_;
    delete g_0000000141E0FC60;
    delete RecentPlayerOptions_reflection_;
    delete g_0000000141E0FC58;
    delete ClearRecentPlayersOptions_reflection_;
    delete g_0000000141E0FC78;
    delete RecentPlayerRemovedAssignment_reflection_;
    delete g_0000000141E0FC68;
    delete RecentPlayer_reflection_;
    delete g_0000000141E0FC70;
    delete RecentPlayersState_reflection_;
}
