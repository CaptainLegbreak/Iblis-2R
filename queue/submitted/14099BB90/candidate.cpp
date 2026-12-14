struct Vec2_14099BB90
{
    float x;
    float y;
};

extern const float g_000000014165CEE8[2];   // 0x000000014165CEE8
extern const Vec2_14099BB90 g_0000000141D132E0[2];   // 0x0000000141D132E0
extern const Vec2_14099BB90 g_0000000141D132F0[32];   // 0x0000000141D132F0

// 0x000000014099BB90
Vec2_14099BB90 sub_000000014099BB90(int nKind, unsigned int nIndex)
{
    Vec2_14099BB90 tResult = {};
    if (nKind == 1)
        tResult.x = g_000000014165CEE8[nIndex & 1];
    else if (nKind == 2)
    {
        const Vec2_14099BB90& tEntry = g_0000000141D132E0[nIndex & 1];
        Vec2_14099BB90 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    else if (nKind == 3)
    {
        const Vec2_14099BB90& tEntry = g_0000000141D132F0[nIndex & 0x1f];
        Vec2_14099BB90 tCopy = { tEntry.x, tEntry.y };
        return tCopy;
    }
    return tResult;
}
