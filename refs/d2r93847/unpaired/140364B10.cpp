// COLLISION_CheckMask: forwards to 0x140366250 (tail call), the prototype the verified callers use.

struct D2ActiveRoomStrc;

unsigned short COLLISION_GetNearbyMaskedCell(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140366250

// 0x0000000140364B10
unsigned short COLLISION_CheckMask(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    return COLLISION_GetNearbyMaskedCell(pRoom, nX, nY, nMask);
}
