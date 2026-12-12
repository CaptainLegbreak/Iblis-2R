struct Result_140A5DA70
{
    long long nFirst;
    long long nSecond;
};

struct Target_140A5DA70
{
    Result_140A5DA70 Query(int nKind, void* pFirst, void* pSecond, void* pThird);   // 0x0000000140A18630
};

struct Holder_140A5DA70
{
    char pad0[0x20];
    Target_140A5DA70* pTarget;   // 0x20
};

struct Owner_140A5DA70
{
    char pad0[0x30];
    Holder_140A5DA70* pHolder;   // 0x30
    char pad38[0x298 - 0x38];
    int nKind;                   // 0x298

    Result_140A5DA70 Query(void* pFirst, void* pSecond, void* pThird);
};

// 0x0000000140A5DA70
Result_140A5DA70 Owner_140A5DA70::Query(void* pFirst, void* pSecond, void* pThird)
{
    return pHolder->pTarget->Query(nKind, pFirst, pSecond, pThird);
}
