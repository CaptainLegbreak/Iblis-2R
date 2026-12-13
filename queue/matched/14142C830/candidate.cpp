// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_000000014142C830
{
    virtual ~Deletable_000000014142C830();
};

extern Deletable_000000014142C830* g_0000000141E10AA0;   // 0x0000000141E10AA0
extern Deletable_000000014142C830* g_0000000141E10AA8;   // 0x0000000141E10AA8

// 0x000000014142C830
void sub_000000014142C830()
{
    delete g_0000000141E10AA0;
    delete g_0000000141E10AA8;
}
