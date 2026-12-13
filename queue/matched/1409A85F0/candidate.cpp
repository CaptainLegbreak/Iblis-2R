// Builds a pair record (type 1) holding the byte at +0x6C of the units at +0x10 and +0x20.
struct Unit1409A85F0
{
    char unk0x00[0x6c];
    unsigned char nValue;    // +0x6C
};

struct Side1409A85F0
{
    unsigned char nValue;       // +0x00
    unsigned char aUnk1[7];     // +0x01
};

struct Tail1409A85F0
{
    unsigned char nValue;       // +0x00
    unsigned char nUnk1;        // +0x01
};

struct Pair1409A85F0
{
    int nType;                  // +0x00
    Side1409A85F0 first = {};   // +0x04
    Tail1409A85F0 second = {};  // +0x0C
};

class Obj1409A85F0
{
public:
    Pair1409A85F0 GetPair();

    char unk0x00[0x10];
    Unit1409A85F0* pFirst;
    char unk_mid[0x8];
    Unit1409A85F0* pSecond;
};

// 0x00000001409A85F0
Pair1409A85F0 Obj1409A85F0::GetPair()
{
    Pair1409A85F0 pair;
    pair.nType = 1;
    pair.first.nValue = pFirst->nValue;
    pair.second.nValue = pSecond->nValue;
    return pair;
}
