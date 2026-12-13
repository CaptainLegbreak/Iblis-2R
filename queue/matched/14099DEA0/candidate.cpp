// Builds a pair record (type 1) holding the byte at +0x6C of the units at +0x8 and +0x10.
struct Unit14099DEA0
{
    char unk0x00[0x6c];
    unsigned char nValue;    // +0x6C
};

struct Side14099DEA0
{
    unsigned char nValue;       // +0x00
    unsigned char aUnk1[7];     // +0x01
};

struct Tail14099DEA0
{
    unsigned char nValue;       // +0x00
    unsigned char nUnk1;        // +0x01
};

struct Pair14099DEA0
{
    int nType;                  // +0x00
    Side14099DEA0 first = {};   // +0x04
    Tail14099DEA0 second = {};  // +0x0C
};

class Obj14099DEA0
{
public:
    Pair14099DEA0 GetPair();

    char unk0x00[0x8];
    Unit14099DEA0* pFirst;
    Unit14099DEA0* pSecond;
};

// 0x000000014099DEA0
Pair14099DEA0 Obj14099DEA0::GetPair()
{
    Pair14099DEA0 pair;
    pair.nType = 1;
    pair.first.nValue = pFirst->nValue;
    pair.second.nValue = pSecond->nValue;
    return pair;
}
