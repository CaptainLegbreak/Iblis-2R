// Builds a pair record (type 1) holding the byte at +0x6C of the units at +0x38 and +0x48.
struct Unit140926920
{
    char unk0x00[0x6c];
    unsigned char nValue;    // +0x6C
};

struct Side140999560
{
    unsigned char nValue;       // +0x00
    unsigned char aUnk1[7];     // +0x01
};

struct Tail140926920
{
    unsigned char nValue;       // +0x00
    unsigned char nUnk1;        // +0x01
};

struct Pair140926920
{
    int nType;                  // +0x00
    Side140999560 first = {};   // +0x04
    Tail140926920 second = {};  // +0x0C
};

class Obj140926920
{
public:
    Pair140926920 GetPair();

    char unk0x00[0x38];
    Unit140926920* pFirst;
    char unk_mid[0x8];
    Unit140926920* pSecond;
};

// 0x0000000140926920
Pair140926920 Obj140926920::GetPair()
{
    Pair140926920 pair;
    pair.nType = 1;
    pair.first.nValue = pFirst->nValue;
    pair.second.nValue = pSecond->nValue;
    return pair;
}
