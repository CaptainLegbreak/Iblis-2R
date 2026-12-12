extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct Side_98DC50
{
    char pad0[0x6C];
    unsigned char b6C;
};

struct Owner_98DC50
{
    char pad0[0x408];
    Side_98DC50* p408;
    Side_98DC50* p410;
};

struct Pair_98DC50
{
    unsigned char nFirst;
    unsigned char pad1[7];
    unsigned char nSecond;
    unsigned char nD;
};

struct Result_98DC50
{
    int nType;
    Pair_98DC50 tPair;
};

// 0x000000014098DC50
Result_98DC50* sub_000000014098DC50(Owner_98DC50* pOwner, Result_98DC50* pResult)
{
    memset(&pResult->tPair, 0, sizeof(pResult->tPair));
    pResult->nType = 1;
    pResult->tPair.nFirst = pOwner->p410->b6C;
    pResult->tPair.nSecond = pOwner->p408->b6C;
    return pResult;
}
