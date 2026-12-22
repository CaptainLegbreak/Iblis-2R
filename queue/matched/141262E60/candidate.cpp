// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141262E60
{
    virtual ~Deletable_0000000141262E60();
};

extern Deletable_0000000141262E60* ChannelStateChangedNotification_default_instance_;   // 0x0000000141E10208
extern Deletable_0000000141262E60* g_0000000141F67760;   // 0x0000000141F67760
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141262E60* MemberAddedNotification_default_instance_;   // 0x0000000141E10218
extern Deletable_0000000141262E60* g_0000000141F67778;   // 0x0000000141F67778
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141262E60* MemberRemovedNotification_default_instance_;   // 0x0000000141E101F8
extern Deletable_0000000141262E60* g_0000000141F67770;   // 0x0000000141F67770
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141262E60* MemberStateChangedNotification_default_instance_;   // 0x0000000141E10210
extern Deletable_0000000141262E60* g_0000000141F67750;   // 0x0000000141F67750
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141262E60* MemberRoleChangedNotification_default_instance_;   // 0x0000000141E10200
extern Deletable_0000000141262E60* g_0000000141F67748;   // 0x0000000141F67748
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141262E60
void sub_0000000141262E60()
{
    delete ChannelStateChangedNotification_default_instance_;
    delete g_0000000141F67760;
    delete MemberAddedNotification_default_instance_;
    delete g_0000000141F67778;
    delete MemberRemovedNotification_default_instance_;
    delete g_0000000141F67770;
    delete MemberStateChangedNotification_default_instance_;
    delete g_0000000141F67750;
    delete MemberRoleChangedNotification_default_instance_;
    delete g_0000000141F67748;
}
