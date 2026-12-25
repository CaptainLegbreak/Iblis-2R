#include "D2Assert.h"
#pragma pack(push, 1)
struct Packet_1400DE360
{
    unsigned char nId;                      // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
    unsigned char nLevel;                   // 0x05
};
#pragma pack(pop)
struct Unit
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Holder_1401F80B0;
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
void sub_00000001401F76E0(unsigned char nVersion, void* pUnread, int nLevel, int nX, int nY, D2ActiveRoomStrc* pRoom);   // 0x00000001401F76E0

inline Unit* GetPlayer() { return sub_000000014006B290(g_PlayerIndex); }
inline D2ActiveRoomStrc* GetRoom(Unit* p) { return UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(p)); }
inline D2ActiveRoomStrc* GetRoomN(Unit* p) { return p ? UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(p)) : nullptr; }
inline unsigned char GetVersion(Unit* p) { return p ? p->nItemsTxtVersion : g_0000000141C78ABF; }
inline D2ActiveRoomStrc* GetR(Unit* p, unsigned char& n) { if (!p) return nullptr; D2ActiveRoomStrc* r = GetRoom(p); n = p->nItemsTxtVersion; return r; }
inline D2ActiveRoomStrc* GetR2(unsigned char& n) { if (Unit* p = GetPlayer()) { D2ActiveRoomStrc* r = GetRoom(p); n = p->nItemsTxtVersion; return r; } return nullptr; }
inline void GetR3(D2ActiveRoomStrc** r, unsigned char* n) { if (Unit* p = GetPlayer()) { *r = GetRoom(p); *n = p->nItemsTxtVersion; } else *r = nullptr; }
struct Where { D2ActiveRoomStrc* p; unsigned char n; };
inline Where GetW() { Where t = { nullptr, g_0000000141C78ABF }; if (Unit* p = GetPlayer()) { t.p = GetRoom(p); t.n = p->nItemsTxtVersion; } return t; }
// Tells the map about the room the message names, seen from the room the player is in.
// 0x00000001400DE360
void sub_00000001400DE360(const Packet_1400DE360* pPacket)
{
    int nX = pPacket->nX;
    int nY = pPacket->nY;
    D2_ASSERT(g_0000000141C790A8);
    unsigned char nVersion = g_0000000141C78ABF;
    D2ActiveRoomStrc* pRoom; if (Unit* pPlayer = GetPlayer()) { D2ActiveRoomStrc* r = GetRoom(pPlayer); nVersion = pPlayer->nItemsTxtVersion; pRoom = r; } else pRoom = nullptr;
    void* pUnread;
    sub_00000001401F76E0(nVersion, pUnread, pPacket->nLevel, nX, nY, pRoom);
    Holder_1401F80B0* pDrlg = g_0000000141C790A8;
    Notify(reinterpret_cast<char*>(Events()) + 8, &pDrlg);
}
