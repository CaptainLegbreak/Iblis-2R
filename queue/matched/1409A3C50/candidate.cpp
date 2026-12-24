struct Result_1409A3C50
{
    bool bFound;
    bool bExtra;
    int nValue;

    Result_1409A3C50() : bFound(false), bExtra(false), nValue(0) {}
};

struct Map_1409A3C50
{
    Result_1409A3C50 Find(int nKey);   // 0x00000001409A4D50
};

struct Owner_1409A3C50
{
    char pad0[0x298];
    Map_1409A3C50 tMap;   // 0x298

    Result_1409A3C50 Get(int nKey);
};

// 0x00000001409A3C50
Result_1409A3C50 Owner_1409A3C50::Get(int nKey)
{
    Result_1409A3C50 tResult = tMap.Find(nKey);
    if (tResult.bFound)
        return tResult;
    return Result_1409A3C50();
}
