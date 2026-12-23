// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014125F150
{
    virtual ~Deletable_000000014125F150();
};

extern Deletable_000000014125F150* g_0000000141E101E8;   // 0x0000000141E101E8
extern Deletable_000000014125F150* g_0000000141F67738;   // 0x0000000141F67738
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014125F150* SubscribeResponse_default_instance_;   // 0x0000000141E101C0
extern Deletable_000000014125F150* g_0000000141F676E0;   // 0x0000000141F676E0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014125F150* g_0000000141E101E0;   // 0x0000000141E101E0
extern Deletable_000000014125F150* g_0000000141F67718;   // 0x0000000141F67718
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014125F150* g_0000000141E101F0;   // 0x0000000141E101F0
extern Deletable_000000014125F150* g_0000000141F67710;   // 0x0000000141F67710
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014125F150* GetStateResponse_default_instance_;   // 0x0000000141E101C8
extern Deletable_000000014125F150* g_0000000141F676F0;   // 0x0000000141F676F0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014125F150* AddRecentPlayersRequest_default_instance_;   // 0x0000000141E101D8
extern Deletable_000000014125F150* g_0000000141F67740;   // 0x0000000141F67740
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014125F150* ClearRecentPlayersRequest_default_instance_;   // 0x0000000141E101D0
extern Deletable_000000014125F150* g_0000000141F67720;   // 0x0000000141F67720
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014125F150
void sub_000000014125F150()
{
    delete g_0000000141E101E8;
    delete g_0000000141F67738;
    delete SubscribeResponse_default_instance_;
    delete g_0000000141F676E0;
    delete g_0000000141E101E0;
    delete g_0000000141F67718;
    delete g_0000000141E101F0;
    delete g_0000000141F67710;
    delete GetStateResponse_default_instance_;
    delete g_0000000141F676F0;
    delete AddRecentPlayersRequest_default_instance_;
    delete g_0000000141F67740;
    delete ClearRecentPlayersRequest_default_instance_;
    delete g_0000000141F67720;
}
