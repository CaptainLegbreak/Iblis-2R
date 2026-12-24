// iblis: std:c++17
typedef bool (*Handler_1401475E0)(unsigned char nMode);

struct HandlerList_1401475E0
{
    int nKey;                               // 0x00
    int nCount;                             // 0x04
    unsigned short aFlags[8];               // 0x08
    Handler_1401475E0 apfnHandlers[6];      // 0x18
};

struct Game_1401475E0
{
    char unk0x00[0x5C];
    unsigned char nState;                   // 0x5C
};
extern Game_1401475E0* g_0000000141D22448;   // 0x0000000141D22448
extern HandlerList_1401475E0* g_0000000141D25618;   // 0x0000000141D25618
bool sub_00000001401455D0(unsigned char nMode);   // 0x00000001401455D0
bool sub_0000000140145E40(unsigned char nMode);   // 0x0000000140145E40

__forceinline void Insert(int nEvent, int nPos, Handler_1401475E0 pfnHandler, unsigned short nFlags)
{
    for (int i = g_0000000141D25618[nEvent].nCount - 1; i >= nPos; --i)
    {
        g_0000000141D25618[nEvent].apfnHandlers[i + 1] = g_0000000141D25618[nEvent].apfnHandlers[i];
        g_0000000141D25618[nEvent].aFlags[i + 1] = g_0000000141D25618[nEvent].aFlags[i];
    }
    ++g_0000000141D25618[nEvent].nCount;
    g_0000000141D25618[nEvent].apfnHandlers[nPos] = pfnHandler;
    g_0000000141D25618[nEvent].aFlags[nPos] = nFlags;
}

__forceinline bool AddBefore(int nEvent, Handler_1401475E0 pfnHandler, Handler_1401475E0 pfnBefore, unsigned short nFlags)
{
    for (int i = 0; i < g_0000000141D25618[nEvent].nCount; ++i)
        if (g_0000000141D25618[nEvent].apfnHandlers[i] == pfnHandler)
            return true;
    for (int i = 0; i < g_0000000141D25618[nEvent].nCount; ++i)
    {
        if (g_0000000141D25618[nEvent].apfnHandlers[i] == pfnBefore)
        {
            Insert(nEvent, i, pfnHandler, nFlags);
            return true;
        }
    }
    Insert(nEvent, g_0000000141D25618[nEvent].nCount - 1, pfnHandler, nFlags);
    return true;
}

__forceinline bool Remove(int nEvent, Handler_1401475E0 pfnHandler)
{
    for (int i = 0; i < g_0000000141D25618[nEvent].nCount; ++i)
    {
        if (g_0000000141D25618[nEvent].apfnHandlers[i] == pfnHandler)
        {
            for (int j = i; j < g_0000000141D25618[nEvent].nCount - 1; ++j)
            {
                g_0000000141D25618[nEvent].apfnHandlers[j] = g_0000000141D25618[nEvent].apfnHandlers[j + 1];
                g_0000000141D25618[nEvent].aFlags[j] = g_0000000141D25618[nEvent].aFlags[j + 1];
            }
            --g_0000000141D25618[nEvent].nCount;
            return true;
        }
    }
    return true;
}

__forceinline bool IsBlocked()
{
    return g_0000000141D22448 && g_0000000141D22448->nState == 1;
}

// Adds a handler to an event's list, in front of the default one (or of the last), or takes it out again.
// 0x00000001401475E0
unsigned char sub_00000001401475E0(int nEvent, int bAdd)
{
    if (g_0000000141D22448 && g_0000000141D22448->nState == 1)
        return false;
    if (bAdd)
        return AddBefore(nEvent, sub_00000001401455D0, sub_0000000140145E40, 0x1507);
    return Remove(nEvent, sub_00000001401455D0);
}
