// D2BackendServiceSystem.cpp: whether 0x1413B70A0 (with an empty query) reports anything but state 2 for the member
// at +0x549CB0. Written from the disassembly.

struct sub_000000014139DD80_Query
{
    int nKind;                                       // +0x00
    void* pFirst;                                    // +0x08
    unsigned long long nSecond;                      // +0x10
};

int sub_00000001413B70A0(void* pMember, int nArg, sub_000000014139DD80_Query* pQuery);   // 0x00000001413B70A0

// 0x000000014139DD80
bool sub_000000014139DD80(unsigned char* pSystem)
{
    sub_000000014139DD80_Query tQuery;
    tQuery.nKind = 0;
    tQuery.pFirst = nullptr;
    tQuery.nSecond = 0;
    return sub_00000001413B70A0(pSystem + 0x549CB0, 0, &tQuery) != 2;
}
