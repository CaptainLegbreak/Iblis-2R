struct Child_0000000140C3C2C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();              // slot 6 (+0x30)

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_0000000140C3C2C0
{
    Child_0000000140C3C2C0** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_0000000140C3C2C0** begin() const { return ppData; }
    Child_0000000140C3C2C0** end() const { return ppData + nSize; }
};

struct Manager_0000000140C3C2C0
{
    unsigned char aUnknown00[0x58];
    Children_0000000140C3C2C0 tChildren;   // 0x58
};

extern bool g_0000000141DBBC2C;   // 0x0000000141DBBC2C
struct OptionalInt_140C3B7C0;
extern OptionalInt_140C3B7C0 g_0000000141DBBC28;   // 0x0000000141DBBC28
void sub_0000000140C3C3A0(Manager_0000000140C3C2C0* pManager, int nValue);   // 0x0000000140C3C3A0
void sub_0000000140120D50(const void* pPacket, int nSize);   // 0x0000000140120D50
// iblis: differs the same parameters, under the types this unit uses
#pragma pack(push, 1)
struct Packet_140120D50
{
    unsigned char nCommand;
};
#pragma pack(pop)
inline void CLIENT_SendCommand(unsigned char nCommand)
{
    Packet_140120D50 tPacket;
    tPacket.nCommand = nCommand;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
void sub_0000000140C3D5B0(Manager_0000000140C3C2C0* pManager);   // 0x0000000140C3D5B0

// Applies the pending value once if one is waiting, runs the 0x3E step and the manager's own update, then updates
// every active child.
// 0x0000000140C3C2C0
void sub_0000000140C3C2C0(Manager_0000000140C3C2C0* pManager)
{
    if (g_0000000141DBBC2C)
    {
        sub_0000000140C3C3A0(pManager, (*(int*)&g_0000000141DBBC28));
        g_0000000141DBBC2C = false;
    }
    CLIENT_SendCommand(0x3E);
    sub_0000000140C3D5B0(pManager);
    for (Child_0000000140C3C2C0* pChild : pManager->tChildren)
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
