struct Source_140565CD0
{
    char pad_0000[0xD8];            // 0x00
    void* pD8;                      // 0xD8
};

struct Event_140565CD0
{
    Source_140565CD0* pSource;      // 0x00
    void* p08;                      // 0x08
    char b10;                       // 0x10
    char b11;                       // 0x11
    float f14;                      // 0x14
    int n18;                        // 0x18
    int n1C;                        // 0x1C
};

struct Message_140565CD0
{
    int nType;                      // 0x00
    int n04;                        // 0x04
    void* pD8;                      // 0x08
    Source_140565CD0* pSource;      // 0x10
    void* p18;                      // 0x18
    char b20;                       // 0x20
    char b21;                       // 0x21
    float f24;                      // 0x24
    int n28;                        // 0x28
    int n2C;                        // 0x2C
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    void* p50;                      // 0x50
    void* p58;                      // 0x58
    void* p60;                      // 0x60
    void* p68;                      // 0x68
    void* p70;                      // 0x70
    void* p78;                      // 0x78
};

struct sub_0000000140565F30_Unit;

struct Entry_14057BEF0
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

    Entry_14057BEF0() {}
};

struct Array_14057BEF0;
void sub_000000014057BDF0(Array_14057BEF0* pThis, const Entry_14057BEF0* pEntry);   // 0x000000014057BDF0

struct Owner_140565CD0
{
    char pad_0000[0x1010];          // 0x0000
    char aQueue[0x8];               // 0x1010
};

// Queues a type-8 message built from the event (its source, the source's +0xD8 pointer when there is a source, and the payload).
// 0x0000000140565CD0
void sub_0000000140565CD0(Owner_140565CD0* pOwner, const Event_140565CD0* pEvent)
{
    Message_140565CD0 message;
    message.nType = 8;
    message.pSource = pEvent->pSource;
    message.pD8 = pEvent->pSource ? pEvent->pSource->pD8 : nullptr;
    message.p18 = pEvent->p08;
    message.b20 = pEvent->b10;
    message.b21 = pEvent->b11;
    message.f24 = pEvent->f14;
    message.n28 = pEvent->n18;
    message.n2C = pEvent->n1C;
    sub_000000014057BDF0((Array_14057BEF0*)pOwner->aQueue, (const Entry_14057BEF0*)((Entry_14057BEF0*)&message));
}
