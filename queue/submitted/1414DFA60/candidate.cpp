struct Element_1414DFA60
{
    char unk0x00[0x1E8];

    ~Element_1414DFA60();   // 0x00000001414DFAA0
};

struct Pair_1414DFA60
{
    char unk0x00[0x10];
    Element_1414DFA60 aElements[2];         // 0x10

    ~Pair_1414DFA60();
};

// 0x00000001414DFA60
Pair_1414DFA60::~Pair_1414DFA60()
{
}
