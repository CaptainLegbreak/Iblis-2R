// Builds a pair record (type 1) holding the byte at +0x6C of the units at +0x10 and +0x18.
struct Unit14090F9C0
{
    char unk0x00[0x6c];
    unsigned char nValue;    // +0x6C
};

struct Side140982560
{
    unsigned char nValue;       // +0x00
    unsigned char aUnk1[7];     // +0x01
};

struct Tail14090F9C0
{
    unsigned char nValue;       // +0x00
    unsigned char nUnk1;        // +0x01
};

struct Pair14090F9C0
{
    int nType;                  // +0x00
    Side140982560 first = {};   // +0x04
    Tail14090F9C0 second = {};  // +0x0C
};

class Obj14090F9C0
{
public:
    Pair14090F9C0 GetPair();

    char unk0x00[0x10];
    Unit14090F9C0* pFirst;

    Unit14090F9C0* pSecond;
};

// 0x000000014090F9C0
Pair14090F9C0 Obj14090F9C0::GetPair()
{
    Pair14090F9C0 pair;
    pair.nType = 1;
    pair.first.nValue = pFirst->nValue;
    pair.second.nValue = pSecond->nValue;
    return pair;
}
