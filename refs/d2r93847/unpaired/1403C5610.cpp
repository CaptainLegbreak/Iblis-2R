// Walks the line from a packed point (x in the low, y in the high 16 bits) with the walker's room (+0x20),
// collision pattern (+0x5C) and move test (+0x64) through 0x140364700; the last free point goes to *pTarget.

struct D2ActiveRoomStrc;

struct sub_00000001403C5610_Point
{
    unsigned short nX;                               // +0x00
    unsigned short nY;                               // +0x02
};

struct sub_00000001403C5610_Walker
{
    char _unk0x00[0x20];
    D2ActiveRoomStrc* pRoom;                         // +0x20
    char _unk0x28[0x34];
    int nCollisionPattern;                           // +0x5C
    char _unk0x60[0x4];
    int nMoveTest;                                   // +0x64
};

int sub_0000000140364700(D2ActiveRoomStrc* pRoom, unsigned short nX, unsigned short nY, unsigned short* pTargetX, unsigned short* pTargetY, int nCollisionPattern, int nArg7);   // 0x0000000140364700

// 0x00000001403C5610
int sub_00000001403C5610(sub_00000001403C5610_Walker* pWalker, unsigned int nPoint, sub_00000001403C5610_Point* pTarget)
{
    return sub_0000000140364700(pWalker->pRoom, nPoint, nPoint >> 16, &pTarget->nX, &pTarget->nY, pWalker->nCollisionPattern, pWalker->nMoveTest);
}
