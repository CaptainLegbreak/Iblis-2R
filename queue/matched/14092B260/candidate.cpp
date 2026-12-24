// Builds a pair record (type 1) holding the byte at +0x6C of the units at +0x8 and +0x10.
struct Unit14092B260
{
    char unk0x00[0x6c];
    unsigned char nValue;    // +0x6C
};

struct Side14099DEA0
{
    unsigned char nValue;       // +0x00
    unsigned char aUnk1[7];     // +0x01
};

struct Tail14092B260
{
    unsigned char nValue;       // +0x00
    unsigned char nUnk1;        // +0x01
};

struct Pair14092B260
{
    int nType;                  // +0x00
    Side14099DEA0 first = {};   // +0x04
    Tail14092B260 second = {};  // +0x0C
};

class Obj14092B260
{
public:
    Pair14092B260 GetPair();

    char unk0x00[0x8];
    Unit14092B260* pFirst;
    Unit14092B260* pSecond;
};

// 0x000000014092B260
Pair14092B260 Obj14092B260::GetPair()
{
    Pair14092B260 pair;
    pair.nType = 1;
    pair.first.nValue = pFirst->nValue;
    pair.second.nValue = pSecond->nValue;
    return pair;
}
