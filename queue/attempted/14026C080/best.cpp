struct Unk14026C080
{
    struct Head { void* a; void* b; void* c; void* d; Head() : a(nullptr), b(nullptr), c(nullptr), d(nullptr) {} } tHead;   // 0x00
    __int64 n20;                            // 0x20
    int n28;                                // 0x28

    Unk14026C080();
};

// 0x000000014026C080
Unk14026C080::Unk14026C080()
    : tHead(), n20(100), n28(-1)
{
}
