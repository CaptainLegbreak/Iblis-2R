// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412B9850
{
    virtual ~Deletable_00000001412B9850();
};

extern Deletable_00000001412B9850* CreateChannelServerOptions_default_instance_;   // 0x0000000141E10518
extern Deletable_00000001412B9850* g_0000000141F67E38;   // 0x0000000141F67E38
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412B9850* g_0000000141E10520;   // 0x0000000141E10520
extern Deletable_00000001412B9850* g_0000000141F67E40;   // 0x0000000141F67E40
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412B9850* ChannelStateAssignment_default_instance_;   // 0x0000000141E10510
extern Deletable_00000001412B9850* g_0000000141F67E60;   // 0x0000000141F67E60
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412B9850* UpdateMemberStateOptions_default_instance_;   // 0x0000000141E10530
extern Deletable_00000001412B9850* g_0000000141F67E48;   // 0x0000000141F67E48
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412B9850* MemberStateAssignment_default_instance_;   // 0x0000000141E10538
extern Deletable_00000001412B9850* g_0000000141F67E70;   // 0x0000000141F67E70
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412B9850* ActiveChannelDescription_default_instance_;   // 0x0000000141E10528
extern Deletable_00000001412B9850* g_0000000141F67E88;   // 0x0000000141F67E88
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412B9850
void sub_00000001412B9850()
{
    delete CreateChannelServerOptions_default_instance_;
    delete g_0000000141F67E38;
    delete g_0000000141E10520;
    delete g_0000000141F67E40;
    delete ChannelStateAssignment_default_instance_;
    delete g_0000000141F67E60;
    delete UpdateMemberStateOptions_default_instance_;
    delete g_0000000141F67E48;
    delete MemberStateAssignment_default_instance_;
    delete g_0000000141F67E70;
    delete ActiveChannelDescription_default_instance_;
    delete g_0000000141F67E88;
}
