// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_0000000141397D10
{
    virtual ~Deletable_0000000141397D10();
};

extern Deletable_0000000141397D10* g_0000000141D21858;   // 0x0000000141D21858
extern Deletable_0000000141397D10* g_0000000141D21860;   // 0x0000000141D21860

// 0x0000000141397D10
void sub_0000000141397D10()
{
    delete g_0000000141D21858;
    delete g_0000000141D21860;
}
