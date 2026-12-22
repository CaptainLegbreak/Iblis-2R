// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014128B270
{
    virtual ~Deletable_000000014128B270();
};

extern Deletable_000000014128B270* LogonCompleteNotification_default_instance_;   // 0x0000000141E10380
extern Deletable_000000014128B270* g_0000000141F67AE0;   // 0x0000000141F67AE0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014128B270* LogonQueueUpdateNotification_default_instance_;   // 0x0000000141E10388
extern Deletable_000000014128B270* g_0000000141F67AD0;   // 0x0000000141F67AD0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014128B270* g_0000000141E10390;   // 0x0000000141E10390
extern Deletable_000000014128B270* g_0000000141F67AC8;   // 0x0000000141F67AC8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014128B270
void sub_000000014128B270()
{
    delete LogonCompleteNotification_default_instance_;
    delete g_0000000141F67AE0;
    delete LogonQueueUpdateNotification_default_instance_;
    delete g_0000000141F67AD0;
    delete g_0000000141E10390;
    delete g_0000000141F67AC8;
}
