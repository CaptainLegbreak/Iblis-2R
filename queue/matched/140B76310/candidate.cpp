// Resets a connection: runs its three reset helpers, clears its 0x928-byte and 0x188-byte blocks, sets flag 0x10,
// marks two fields as unset and resets both of its states.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct State_140BA1FB0;

struct Range_140B76310
{
    void* pFirst;
    void* pLast;
    void* pEnd;
    void* pUnk18;
};

struct Connection_140B88000
{
    char aUnk000[0x1D8];
    char aBlock1D8[0x928];                      // 0x1D8
    char aUnkB00[0xB38 - 0xB00];
    char aBlockB38[0x188];                      // 0xB38
    char aUnkCC0[0xCC8 - 0xCC0];
    int nCC8;                                   // 0xCC8
    char aUnkCCC[0xD18 - 0xCCC];
    long long nD18;                             // 0xD18
    char aUnkD20[0xDC8 - 0xD20];
    char aStateDC8[0xDF0 - 0xDC8];              // 0xDC8
    char aStateDF0[0xE18 - 0xDF0];              // 0xDF0
    Range_140B76310 tE18;                       // 0xE18
};

void sub_0000000140B88000(Connection_140B88000* pConnection);   // 0x0000000140B88000
void sub_0000000140B855D0(Connection_140B88000* pConnection);   // 0x0000000140B855D0
void sub_0000000140B85C70(Connection_140B88000* pConnection);   // 0x0000000140B85C70
void sub_0000000140B8C7D0(Connection_140B88000* pConnection);   // 0x0000000140B8C7D0
void sub_0000000140BA1FB0(State_140BA1FB0* pState);   // 0x0000000140BA1FB0

// 0x0000000140B76310
void sub_0000000140B76310(Connection_140B88000* pConnection)
{
    sub_0000000140B88000(pConnection);
    sub_0000000140B855D0(pConnection);
    memset(pConnection->aBlock1D8, 0, sizeof(pConnection->aBlock1D8));
    sub_0000000140B85C70(pConnection);
    memset(pConnection->aBlockB38, 0, sizeof(pConnection->aBlockB38));
    sub_0000000140B8C7D0(pConnection);
    *(unsigned int*)&pConnection->aBlockB38[0x34] |= 0x10;
    pConnection->nD18 = -1;
    pConnection->nCC8 = 0;
    memset(&pConnection->tE18, 0, sizeof(pConnection->tE18));
    sub_0000000140BA1FB0((State_140BA1FB0*)pConnection->aStateDC8);
    sub_0000000140BA1FB0((State_140BA1FB0*)pConnection->aStateDF0);
}
