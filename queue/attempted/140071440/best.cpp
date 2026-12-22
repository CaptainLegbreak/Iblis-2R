// Creates a local object with the next id (the counter skips -1): for owner 1 it is sent as a request built from the
// four values; otherwise the owner unit is marked (flags 0x600000) and the object is created on it directly.
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
extern int g_00000001419D4168;   // 0x00000001419D4168
void* sub_000000014027DC70(int nFirst, int nSecond);   // 0x000000014027DC70
void* sub_000000014006F640(void* pOwner, int nId, int nType, int nFirst, int nSecond, int nThird, int nFourth, bool bFlag);   // 0x000000014006F640
void* sub_0000000140083210();   // 0x0000000140083210

struct Request_140071440
{
    int nId;                                // 0x00
    int n04;
    int nType;                              // 0x08
    int n0C;
    int nX;                                 // 0x10
    int n14;
    int nY;                                 // 0x18
    int n1C;
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int nOwner;                             // 0x30
    int n34;
};
void sub_0000000140070C90(Request_140071440* pRequest, void* p2, void* p3, void* p4, short n5, int nOwner, void** ppContext);   // 0x0000000140070C90

struct Unit_140071440
{
    char pad000[0x124];
    unsigned int dwFlagsEx;                 // 0x124
};

// 0x0000000140071440
void sub_0000000140071440(int nType, int nX, int nY, int nOwner, int nExtra)
{
    int nId = g_00000001419D4168 + 1;
    if (nId == -1)
        nId = 0;
    g_00000001419D4168 = nId;
    if (nOwner == 1)
    {
        Request_140071440 tRequest = {};
        tRequest.nId = nId;
        tRequest.nType = nType;
        tRequest.nX = nX;
        tRequest.nY = nY;
        tRequest.nOwner = nOwner;
        void* pContext = sub_0000000140083210();
        sub_0000000140070C90(&tRequest, nullptr, nullptr, nullptr, 0, nOwner, &pContext);
        return;
    }
    Unit_140071440* pUnit = (Unit_140071440*)sub_000000014027DC70(g_0000000141D67CD0, nOwner);
    if (!pUnit)
        return;
    pUnit->dwFlagsEx |= 0x600000;
    sub_000000014006F640(pUnit, g_00000001419D4168, nType, nX, nY, nOwner, nExtra, false);
}
