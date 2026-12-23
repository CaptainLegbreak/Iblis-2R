// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140737ED0
{
    virtual ~Deletable_0000000140737ED0();
};

extern Deletable_0000000140737ED0* KeybindingsUpdated_default_instance_;   // 0x0000000141DDCDE0
extern Deletable_0000000140737ED0* g_0000000141EF83B0;   // 0x0000000141EF83B0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140737ED0* g_0000000141DDCDE8;   // 0x0000000141DDCDE8
extern Deletable_0000000140737ED0* g_0000000141EF83C8;   // 0x0000000141EF83C8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140737ED0
void sub_0000000140737ED0()
{
    delete KeybindingsUpdated_default_instance_;
    delete g_0000000141EF83B0;
    delete g_0000000141DDCDE8;
    delete g_0000000141EF83C8;
}
