struct Result_140A16860
{
    bool bFound;
    bool bExtra;
    int nValue;

    Result_140A16860() : bFound(false), bExtra(false), nValue(0) {}
};

struct Map_140A16860
{
    Result_140A16860 Find(int nKey);   // 0x0000000140A17960
};

struct Owner_140A16860
{
    char pad0[0x298];
    Map_140A16860 tMap;   // 0x298

    Result_140A16860 Get(int nKey);
};

// 0x0000000140A16860
Result_140A16860 Owner_140A16860::Get(int nKey)
{
    Result_140A16860 tResult = tMap.Find(nKey);
    if (tResult.bFound)
        return tResult;
    return Result_140A16860();
}
