struct Element_141451430
{
    char unk0x00[0x1E8];

    ~Element_141451430();   // 0x0000000141451470
};

struct Pair_141451430
{
    char unk0x00[0x10];
    Element_141451430 aElements[2];         // 0x10

    ~Pair_141451430();
};

// 0x0000000141451430
Pair_141451430::~Pair_141451430()
{
}
