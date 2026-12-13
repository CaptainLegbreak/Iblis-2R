// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_0000000141426B40
{
    virtual ~Deletable_0000000141426B40();
};

extern Deletable_0000000141426B40* g_0000000141E10A70;   // 0x0000000141E10A70
extern Deletable_0000000141426B40* g_0000000141E10A68;   // 0x0000000141E10A68

// 0x0000000141426B40
void sub_0000000141426B40()
{
    delete g_0000000141E10A70;
    delete g_0000000141E10A68;
}
