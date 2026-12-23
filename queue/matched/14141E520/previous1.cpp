// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_000000014141E520
{
    virtual ~Deletable_000000014141E520();
};

extern Deletable_000000014141E520* g_0000000141E10A00;   // 0x0000000141E10A00
extern Deletable_000000014141E520* g_0000000141E10A08;   // 0x0000000141E10A08

// 0x000000014141E520
void sub_000000014141E520()
{
    delete g_0000000141E10A00;
    delete g_0000000141E10A08;
}
