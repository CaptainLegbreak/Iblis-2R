// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct Deletable_0000000141419300
{
    virtual ~Deletable_0000000141419300();
};

extern Deletable_0000000141419300* g_0000000141E109C8;   // 0x0000000141E109C8
extern Deletable_0000000141419300* g_0000000141E109C0;   // 0x0000000141E109C0

// 0x0000000141419300
void sub_0000000141419300()
{
    delete g_0000000141E109C8;
    delete g_0000000141E109C0;
}
