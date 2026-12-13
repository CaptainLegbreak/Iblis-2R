// Resets a block of the object: mode 5, three cleared 64-bit counters and a cleared flag; returns the object.
struct Obj1408571C0
{
    Obj1408571C0();

    char unk0x000[0xc8];
    int nMode;                  // +0xC8
    char unk0x0CC[0x44];
    bool bFlag;                 // +0x110
    char unk0x111[7];
    long long nFirst;           // +0x118
    long long nSecond;          // +0x120
    long long nThird;           // +0x128
};

// 0x00000001408571C0
Obj1408571C0::Obj1408571C0()
    : nMode(5), bFlag(false), nFirst(0), nSecond(0), nThird(0)
{
}
