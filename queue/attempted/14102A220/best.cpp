struct Block_14102A220
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
    void* p4;

    Block_14102A220() : p0(nullptr), p1(nullptr), p2(nullptr), p3(nullptr), p4(nullptr) {}
};

struct Object_14102A220
{
    Block_14102A220 tBlock;  // 0x00
    void* pCurrent;         // 0x28
    void* pArg1;            // 0x30
    void* pArg2;            // 0x38
    void* pArg3;            // 0x40
    void* pArg4;            // 0x48
    int nArg5;              // 0x50
    void* pArg6;            // 0x58
    void* pArg7;            // 0x60
    int nCount;             // 0x68
    int nIndex;             // 0x6C

    Object_14102A220(void* pA1, void* pA2, void* pA3, void* pA4, int nA5, void* pA6, void* pA7);
};

// 0x000000014102A220
Object_14102A220::Object_14102A220(void* pA1, void* pA2, void* pA3, void* pA4, int nA5, void* pA6, void* pA7)
    : pCurrent(nullptr), pArg1(pA1), pArg2(pA2), pArg3(pA3), pArg4(pA4), nArg5(nA5), pArg6(pA6), pArg7(pA7), nCount(0), nIndex(-1)
{
}
