struct Source_140565E00
{
    char pad_0000[0xD8];            // 0x00
    void* pD8;                      // 0xD8
};

struct Event_140565E00
{
    Source_140565E00* pSource;      // 0x00
    int n08;                        // 0x08
    int n0C;                        // 0x0C
    int n10;                        // 0x10
    char b14;                       // 0x14
};

struct Message_140565E00
{
    int nType;                      // 0x00
    int n04;                        // 0x04
    void* pD8;                      // 0x08
    Source_140565E00* pSource;      // 0x10
    int n18;                        // 0x18
    int n1C;                        // 0x1C
    int n20;                        // 0x20
    char b24;                       // 0x24
    void* p28;                      // 0x28
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    void* p50;                      // 0x50
    void* p58;                      // 0x58
    void* p60;                      // 0x60
    void* p68;                      // 0x68
    void* p70;                      // 0x70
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

struct Owner_140565E00
{
    char pad_0000[0x1010];          // 0x0000
    char aQueue[0x8];               // 0x1010
};

// 0x0000000140565E00
void sub_0000000140565E00(Owner_140565E00* pOwner, const Event_140565E00* pEvent)
{
    Message_140565E00 message;
    message.pSource = pEvent->pSource;
    message.nType = 13;
    message.pD8 = pEvent->pSource->pD8;
    message.n18 = pEvent->n08;
    message.n1C = pEvent->n0C;
    message.n20 = pEvent->n10;
    message.b24 = pEvent->b14;
    sub_000000014057BDF0((Array_14057BEF0*)pOwner->aQueue, (const Entry_14057BEF0*)((Entry_14057BEF0*)&message));
}
