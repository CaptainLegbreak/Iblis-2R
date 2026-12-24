struct Source_1404F73B0
{
    char pad_0000[0xD8];            // 0x00
    void* pD8;                      // 0xD8
};

struct Event_1404F73B0
{
    Source_1404F73B0* pSource;      // 0x00
    int n08;                        // 0x08
    int n0C;                        // 0x0C
    int n10;                        // 0x10
    char b14;                       // 0x14
};

struct Message_1404F73B0
{
    int nType;                      // 0x00
    int n04;                        // 0x04
    void* pD8;                      // 0x08
    Source_1404F73B0* pSource;      // 0x10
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

struct sub_00000001404F74E0_Unit;

struct Entry_14050D4E0
{
    int nType;                           // +0x00
    void* pData;                         // +0x08
    sub_00000001404F74E0_Unit* pUnit;    // +0x10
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

    Entry_14050D4E0() {}
};

struct Array_14050D4E0;
void sub_000000014050D3E0(Array_14050D4E0* pThis, const Entry_14050D4E0* pEntry);   // 0x000000014050D3E0

struct Owner_1404F73B0
{
    char pad_0000[0x1010];          // 0x0000
    char aQueue[0x8];               // 0x1010
};

// 0x00000001404F73B0
void sub_00000001404F73B0(Owner_1404F73B0* pOwner, const Event_1404F73B0* pEvent)
{
    Message_1404F73B0 message;
    message.pSource = pEvent->pSource;
    message.nType = 13;
    message.pD8 = pEvent->pSource->pD8;
    message.n18 = pEvent->n08;
    message.n1C = pEvent->n0C;
    message.n20 = pEvent->n10;
    message.b24 = pEvent->b14;
    sub_000000014050D3E0((Array_14050D4E0*)pOwner->aQueue, (const Entry_14050D4E0*)((Entry_14050D4E0*)&message));
}
