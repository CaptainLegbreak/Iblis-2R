struct Vec2_140928F50
{
    float x;
    float y;
};

extern const float g_000000014157B538[2];   // 0x000000014157B538
extern const Vec2_140928F50 g_0000000141C24110[2];   // 0x0000000141C24110
extern const Vec2_140928F50 g_0000000141C24120[32];   // 0x0000000141C24120

// 0x0000000140928F50
Vec2_140928F50 sub_0000000140928F50(int nKind, unsigned int nIndex)
{
    Vec2_140928F50 tResult = {};
    if (nKind == 1)
        tResult.x = g_000000014157B538[nIndex & 1];
    else if (nKind == 2)
    {
        const Vec2_140928F50& tEntry = g_0000000141C24110[nIndex & 1];
        Vec2_140928F50 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    else if (nKind == 3)
    {
        const Vec2_140928F50& tEntry = g_0000000141C24120[nIndex & 0x1f];
        Vec2_140928F50 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    return tResult;
}
