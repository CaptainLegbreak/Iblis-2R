// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140722320
{
    virtual ~Deletable_0000000140722320();
};

extern Deletable_0000000140722320* QuestUpdate_default_instance_;   // 0x0000000141DDCD68
extern Deletable_0000000140722320* g_0000000141EF8280;   // 0x0000000141EF8280
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140722320* g_0000000141DDCD70;   // 0x0000000141DDCD70
extern Deletable_0000000140722320* g_0000000141EF8288;   // 0x0000000141EF8288
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140722320
void sub_0000000140722320()
{
    delete QuestUpdate_default_instance_;
    delete g_0000000141EF8280;
    delete g_0000000141DDCD70;
    delete g_0000000141EF8288;
}
