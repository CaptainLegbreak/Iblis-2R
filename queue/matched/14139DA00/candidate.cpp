// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_000000014139DA00
{
    virtual ~Deletable_000000014139DA00();
};

extern Deletable_000000014139DA00* g_0000000141D21890;   // 0x0000000141D21890
extern Deletable_000000014139DA00* g_0000000141D21898;   // 0x0000000141D21898

// 0x000000014139DA00
void sub_000000014139DA00()
{
    delete g_0000000141D21890;
    delete g_0000000141D21898;
}
