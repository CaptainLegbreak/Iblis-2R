// Builds a pair record (type 1) holding the byte at +0x6C of the units at +0x10 and +0x18.
struct Unit140982560
{
    char unk0x00[0x6c];
    unsigned char nValue;    // +0x6C
};

struct Side140982560
{
    unsigned char nValue;       // +0x00
    unsigned char aUnk1[7];     // +0x01
};

struct Tail140982560
{
    unsigned char nValue;       // +0x00
    unsigned char nUnk1;        // +0x01
};

struct Pair140982560
{
    int nType;                  // +0x00
    Side140982560 first = {};   // +0x04
    Tail140982560 second = {};  // +0x0C
};

class Obj140982560
{
public:
    Pair140982560 GetPair();

    char unk0x00[0x10];
    Unit140982560* pFirst;

    Unit140982560* pSecond;
};

// 0x0000000140982560
Pair140982560 Obj140982560::GetPair()
{
    Pair140982560 pair;
    pair.nType = 1;
    pair.first.nValue = pFirst->nValue;
    pair.second.nValue = pSecond->nValue;
    return pair;
}
