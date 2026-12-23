// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412451C0
{
    virtual ~Deletable_00000001412451C0();
};

extern Deletable_00000001412451C0* g_0000000141E100E0;   // 0x0000000141E100E0
extern Deletable_00000001412451C0* FriendAddedNotification_reflection_;   // 0x0000000141F674F8
extern Deletable_00000001412451C0* g_0000000141E100F8;   // 0x0000000141E100F8
extern Deletable_00000001412451C0* FriendRemovedNotification_reflection_;   // 0x0000000141F674E8
extern Deletable_00000001412451C0* g_0000000141E100D0;   // 0x0000000141E100D0
extern Deletable_00000001412451C0* ReceivedInvitationAddedNotification_reflection_;   // 0x0000000141F67508
extern Deletable_00000001412451C0* g_0000000141E100E8;   // 0x0000000141E100E8
extern Deletable_00000001412451C0* ReceivedInvitationRemovedNotification_reflection_;   // 0x0000000141F674E0
extern Deletable_00000001412451C0* g_0000000141E100F0;   // 0x0000000141E100F0
extern Deletable_00000001412451C0* SentInvitationAddedNotification_reflection_;   // 0x0000000141F67500
extern Deletable_00000001412451C0* g_0000000141E100C8;   // 0x0000000141E100C8
extern Deletable_00000001412451C0* SentInvitationRemovedNotification_reflection_;   // 0x0000000141F674A8
extern Deletable_00000001412451C0* g_0000000141E100D8;   // 0x0000000141E100D8
extern Deletable_00000001412451C0* UpdateFriendStateNotification_reflection_;   // 0x0000000141F674B0

// 0x00000001412451C0
void sub_00000001412451C0()
{
    delete g_0000000141E100E0;
    delete FriendAddedNotification_reflection_;
    delete g_0000000141E100F8;
    delete FriendRemovedNotification_reflection_;
    delete g_0000000141E100D0;
    delete ReceivedInvitationAddedNotification_reflection_;
    delete g_0000000141E100E8;
    delete ReceivedInvitationRemovedNotification_reflection_;
    delete g_0000000141E100F0;
    delete SentInvitationAddedNotification_reflection_;
    delete g_0000000141E100C8;
    delete SentInvitationRemovedNotification_reflection_;
    delete g_0000000141E100D8;
    delete UpdateFriendStateNotification_reflection_;
}
