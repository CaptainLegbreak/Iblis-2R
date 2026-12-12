// Posts a type 0x11 event about a unit reference to the queue inside the owner.
struct sub_0000000140565F30_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_0000000140565F30_Ref
{
    sub_0000000140565F30_Unit* pUnit;   // +0x00
    int nIndex;                         // +0x08
};

struct sub_0000000140565F30_Event
{
    int nType;                           // +0x00
    void* pData;                         // +0x08
    sub_0000000140565F30_Unit* pUnit;    // +0x10
    int nIndex;                          // +0x18
    long long unk0x20;
    long long unk0x28;
    long long unk0x30;
    long long unk0x38;
    long long unk0x40;
    long long unk0x48;
    long long unk0x50;
    long long unk0x58;
    long long unk0x60;
    long long unk0x68;
    long long unk0x70;
    long long unk0x78;

    sub_0000000140565F30_Event() {}
};

struct sub_0000000140565F30_Owner
{
    char unk0x0000[0x1010];
    char aQueue[0x08];   // +0x1010
};

void sub_000000014057BDF0(void* pQueue, sub_0000000140565F30_Event* pEvent);   // 0x000000014057BDF0

// 0x0000000140565F30
void sub_0000000140565F30(sub_0000000140565F30_Owner* pThis, const sub_0000000140565F30_Ref* pRef)
{
    sub_0000000140565F30_Event tEvent;
    sub_0000000140565F30_Unit* pUnit = pRef->pUnit;
    tEvent.pUnit = pUnit;
    tEvent.nType = 0x11;
    tEvent.pData = pUnit->pData;
    tEvent.nIndex = pRef->nIndex;
    sub_000000014057BDF0(pThis->aQueue, &tEvent);
}
