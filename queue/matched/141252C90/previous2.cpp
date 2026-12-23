// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141252C90
{
    virtual ~Deletable_0000000141252C90();
};

extern Deletable_0000000141252C90* Target_default_instance_;   // 0x0000000141E10158
extern Deletable_0000000141252C90* g_0000000141F675E8;   // 0x0000000141F675E8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141252C90* TargetIdentity_default_instance_;   // 0x0000000141E10150
extern Deletable_0000000141252C90* g_0000000141F675C0;   // 0x0000000141F675C0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141252C90* Subscription_default_instance_;   // 0x0000000141E10140
extern Deletable_0000000141252C90* g_0000000141F675C8;   // 0x0000000141F675C8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141252C90* Notification_default_instance_;   // 0x0000000141E10148
extern Deletable_0000000141252C90* g_0000000141F675F0;   // 0x0000000141F675F0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141252C90
void sub_0000000141252C90()
{
    delete Target_default_instance_;
    delete g_0000000141F675E8;
    delete TargetIdentity_default_instance_;
    delete g_0000000141F675C0;
    delete Subscription_default_instance_;
    delete g_0000000141F675C8;
    delete Notification_default_instance_;
    delete g_0000000141F675F0;
}
