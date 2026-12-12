// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_0000000141424610
{
    virtual ~Deletable_0000000141424610();
};

extern Deletable_0000000141424610* g_0000000141E10A58;   // 0x0000000141E10A58
extern Deletable_0000000141424610* g_0000000141E10A50;   // 0x0000000141E10A50

// 0x0000000141424610
void sub_0000000141424610()
{
    delete g_0000000141E10A58;
    delete g_0000000141E10A50;
}
