struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

struct Room_1402AB0A0;

struct D2PathInfoStrc
{
    char unk0x00[8];
    Room_1402AB0A0* pStartRoom;         // 0x08
    char unk0x10[0x20];
    int nCollisionPattern;              // 0x30
    int nCollisionMask;                 // 0x34
};

struct D2PathFoWallNodeStrc
{
    D2PathPointStrc tPoint;             // 0x00
};

struct D2PathFoWallContextStrc;

int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
int sub_00000001402FBFF0(D2PathInfoStrc* pPathInfo, D2PathFoWallContextStrc* pContext, D2PathFoWallNodeStrc* pNode, D2PathPointStrc tNewPointCoord, D2PathPointStrc tTargetCoord);   // 0x00000001402FBFF0

// 0x00000001402FC4B0
int PATH_AStar_ExploreChildren(D2PathInfoStrc* pPathInfo, D2PathFoWallContextStrc* pContext, D2PathFoWallNodeStrc* pNode, D2PathPointStrc tTargetCoord)
{
    Room_1402AB0A0* pRoom = pPathInfo->pStartRoom;
    const int nCollisionPattern = pPathInfo->nCollisionPattern;
    const int nCollisionMask = pPathInfo->nCollisionMask;
    D2PathPointStrc tNew;

    tNew.X = pNode->tPoint.X - 1;
    tNew.Y = pNode->tPoint.Y - 1;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    tNew.X = pNode->tPoint.X - 1;
    tNew.Y = pNode->tPoint.Y + 1;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    tNew.X = pNode->tPoint.X + 1;
    tNew.Y = pNode->tPoint.Y - 1;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    tNew.X = pNode->tPoint.X + 1;
    tNew.Y = pNode->tPoint.Y + 1;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    tNew.X = pNode->tPoint.X - 1;
    tNew.Y = pNode->tPoint.Y;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    tNew.X = pNode->tPoint.X;
    tNew.Y = pNode->tPoint.Y - 1;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    tNew.X = pNode->tPoint.X + 1;
    tNew.Y = pNode->tPoint.Y;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    tNew.X = pNode->tPoint.X;
    tNew.Y = pNode->tPoint.Y + 1;
    if (!sub_00000001402ABEC0(pRoom, tNew.X, tNew.Y, nCollisionPattern, nCollisionMask) && !sub_00000001402FBFF0(pPathInfo, pContext, pNode, tNew, tTargetCoord))
    {
        return 0;
    }

    return 1;
}
