struct Result_1409EAD30
{
    long long nFirst;
    long long nSecond;
};

struct Target_1409EAD30
{
    Result_1409EAD30 Query(int nKind, void* pFirst, void* pSecond, void* pThird);   // 0x00000001409A5A20
};

struct Holder_1409EAD30
{
    char pad0[0x20];
    Target_1409EAD30* pTarget;   // 0x20
};

struct Owner_1409EAD30
{
    char pad0[0x30];
    Holder_1409EAD30* pHolder;   // 0x30
    char pad38[0x298 - 0x38];
    int nKind;                   // 0x298

    Result_1409EAD30 Query(void* pFirst, void* pSecond, void* pThird);
};

// 0x00000001409EAD30
Result_1409EAD30 Owner_1409EAD30::Query(void* pFirst, void* pSecond, void* pThird)
{
    return pHolder->pTarget->Query(nKind, pFirst, pSecond, pThird);
}
