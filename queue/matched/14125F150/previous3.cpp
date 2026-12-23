// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014125F150
{
    virtual ~Deletable_000000014125F150();
};

extern Deletable_000000014125F150* g_0000000141E101E8;   // 0x0000000141E101E8
extern Deletable_000000014125F150* SubscribeRequest_reflection_;   // 0x0000000141F67738
extern Deletable_000000014125F150* SubscribeResponse_default_instance_;   // 0x0000000141E101C0
extern Deletable_000000014125F150* SubscribeResponse_reflection_;   // 0x0000000141F676E0
extern Deletable_000000014125F150* g_0000000141E101E0;   // 0x0000000141E101E0
extern Deletable_000000014125F150* UnsubscribeRequest_reflection_;   // 0x0000000141F67718
extern Deletable_000000014125F150* g_0000000141E101F0;   // 0x0000000141E101F0
extern Deletable_000000014125F150* GetStateRequest_reflection_;   // 0x0000000141F67710
extern Deletable_000000014125F150* GetStateResponse_default_instance_;   // 0x0000000141E101C8
extern Deletable_000000014125F150* GetStateResponse_reflection_;   // 0x0000000141F676F0
extern Deletable_000000014125F150* AddRecentPlayersRequest_default_instance_;   // 0x0000000141E101D8
extern Deletable_000000014125F150* AddRecentPlayersRequest_reflection_;   // 0x0000000141F67740
extern Deletable_000000014125F150* ClearRecentPlayersRequest_default_instance_;   // 0x0000000141E101D0
extern Deletable_000000014125F150* ClearRecentPlayersRequest_reflection_;   // 0x0000000141F67720

// 0x000000014125F150
void sub_000000014125F150()
{
    delete g_0000000141E101E8;
    delete SubscribeRequest_reflection_;
    delete SubscribeResponse_default_instance_;
    delete SubscribeResponse_reflection_;
    delete g_0000000141E101E0;
    delete UnsubscribeRequest_reflection_;
    delete g_0000000141E101F0;
    delete GetStateRequest_reflection_;
    delete GetStateResponse_default_instance_;
    delete GetStateResponse_reflection_;
    delete AddRecentPlayersRequest_default_instance_;
    delete AddRecentPlayersRequest_reflection_;
    delete ClearRecentPlayersRequest_default_instance_;
    delete ClearRecentPlayersRequest_reflection_;
}
