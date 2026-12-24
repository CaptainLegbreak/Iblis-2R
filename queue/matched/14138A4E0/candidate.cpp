// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_000000014138A4E0
{
    virtual ~Deletable_000000014138A4E0();
};

extern Deletable_000000014138A4E0* g_0000000141D217B8;   // 0x0000000141D217B8
extern Deletable_000000014138A4E0* g_0000000141D217B0;   // 0x0000000141D217B0

// 0x000000014138A4E0
void sub_000000014138A4E0()
{
    delete g_0000000141D217B8;
    delete g_0000000141D217B0;
}
