// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141416700
{
    virtual ~Deletable_0000000141416700();
};

extern Deletable_0000000141416700* g_0000000141E109B0;   // 0x0000000141E109B0
extern Deletable_0000000141416700* g_0000000141E109A8;   // 0x0000000141E109A8
extern Deletable_0000000141416700* g_0000000141E109B8;   // 0x0000000141E109B8

// 0x0000000141416700
void sub_0000000141416700()
{
    delete g_0000000141E109B0;
    delete g_0000000141E109A8;
    delete g_0000000141E109B8;
}
