// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141262E60
{
    virtual ~Deletable_0000000141262E60();
};

extern Deletable_0000000141262E60* ChannelStateChangedNotification_default_instance_;   // 0x0000000141E10208
extern Deletable_0000000141262E60* ChannelStateChangedNotification_reflection_;   // 0x0000000141F67760
extern Deletable_0000000141262E60* MemberAddedNotification_default_instance_;   // 0x0000000141E10218
extern Deletable_0000000141262E60* MemberAddedNotification_reflection_;   // 0x0000000141F67778
extern Deletable_0000000141262E60* MemberRemovedNotification_default_instance_;   // 0x0000000141E101F8
extern Deletable_0000000141262E60* MemberRemovedNotification_reflection_;   // 0x0000000141F67770
extern Deletable_0000000141262E60* MemberStateChangedNotification_default_instance_;   // 0x0000000141E10210
extern Deletable_0000000141262E60* MemberStateChangedNotification_reflection_;   // 0x0000000141F67750
extern Deletable_0000000141262E60* MemberRoleChangedNotification_default_instance_;   // 0x0000000141E10200
extern Deletable_0000000141262E60* MemberRoleChangedNotification_reflection_;   // 0x0000000141F67748

// 0x0000000141262E60
void sub_0000000141262E60()
{
    delete ChannelStateChangedNotification_default_instance_;
    delete ChannelStateChangedNotification_reflection_;
    delete MemberAddedNotification_default_instance_;
    delete MemberAddedNotification_reflection_;
    delete MemberRemovedNotification_default_instance_;
    delete MemberRemovedNotification_reflection_;
    delete MemberStateChangedNotification_default_instance_;
    delete MemberStateChangedNotification_reflection_;
    delete MemberRoleChangedNotification_default_instance_;
    delete MemberRoleChangedNotification_reflection_;
}
