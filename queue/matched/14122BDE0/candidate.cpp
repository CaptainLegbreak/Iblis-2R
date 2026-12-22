// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014122BDE0
{
    virtual ~Deletable_000000014122BDE0();
};

extern Deletable_000000014122BDE0* g_0000000141E0FFE8;   // 0x0000000141E0FFE8
extern Deletable_000000014122BDE0* g_0000000141F67328;   // 0x0000000141F67328
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014122BDE0* SubscribeResponse_default_instance_;   // 0x0000000141E0FFE0
extern Deletable_000000014122BDE0* g_0000000141F672C0;   // 0x0000000141F672C0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014122BDE0* g_0000000141E0FFF8;   // 0x0000000141E0FFF8
extern Deletable_000000014122BDE0* g_0000000141F67308;   // 0x0000000141F67308
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014122BDE0* g_0000000141E0FFF0;   // 0x0000000141E0FFF0
extern Deletable_000000014122BDE0* g_0000000141F67300;   // 0x0000000141F67300
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014122BDE0* GetStateResponse_default_instance_;   // 0x0000000141E10010
extern Deletable_000000014122BDE0* g_0000000141F672D8;   // 0x0000000141F672D8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014122BDE0* BlockPlayerRequest_default_instance_;   // 0x0000000141E10008
extern Deletable_000000014122BDE0* g_0000000141F672F8;   // 0x0000000141F672F8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014122BDE0* UnblockPlayerRequest_default_instance_;   // 0x0000000141E10000
extern Deletable_000000014122BDE0* g_0000000141F67310;   // 0x0000000141F67310
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014122BDE0
void sub_000000014122BDE0()
{
    delete g_0000000141E0FFE8;
    delete g_0000000141F67328;
    delete SubscribeResponse_default_instance_;
    delete g_0000000141F672C0;
    delete g_0000000141E0FFF8;
    delete g_0000000141F67308;
    delete g_0000000141E0FFF0;
    delete g_0000000141F67300;
    delete GetStateResponse_default_instance_;
    delete g_0000000141F672D8;
    delete BlockPlayerRequest_default_instance_;
    delete g_0000000141F672F8;
    delete UnblockPlayerRequest_default_instance_;
    delete g_0000000141F67310;
}
