// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140729980
{
    virtual ~Deletable_0000000140729980();
};

extern Deletable_0000000140729980* GameEnded_default_instance_;   // 0x0000000141DDCD90
extern Deletable_0000000140729980* g_0000000141EF82F0;   // 0x0000000141EF82F0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140729980* g_0000000141DDCD98;   // 0x0000000141DDCD98
extern Deletable_0000000140729980* g_0000000141EF82E8;   // 0x0000000141EF82E8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140729980
void sub_0000000140729980()
{
    delete GameEnded_default_instance_;
    delete g_0000000141EF82F0;
    delete g_0000000141DDCD98;
    delete g_0000000141EF82E8;
}
