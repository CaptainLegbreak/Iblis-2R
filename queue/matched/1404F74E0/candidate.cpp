// Posts a type 0x11 event about a unit reference to the queue inside the owner.
struct sub_00000001404F74E0_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_00000001404F74E0_Ref
{
    sub_00000001404F74E0_Unit* pUnit;   // +0x00
    int nIndex;                         // +0x08
};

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

struct sub_00000001404F74E0_Owner
{
    char unk0x0000[0x1010];
    char aQueue[0x08];   // +0x1010
};

struct Array_14050D4E0;
void sub_000000014050D3E0(Array_14050D4E0* pThis, const Entry_14050D4E0* pEntry);   // 0x000000014050D3E0

// 0x00000001404F74E0
void sub_00000001404F74E0(sub_00000001404F74E0_Owner* pThis, const sub_00000001404F74E0_Ref* pRef)
{
    Entry_14050D4E0 tEvent;
    sub_00000001404F74E0_Unit* pUnit = pRef->pUnit;
    tEvent.pUnit = pUnit;
    tEvent.nType = 0x11;
    tEvent.pData = pUnit->pData;
    tEvent.nIndex = pRef->nIndex;
    sub_000000014050D3E0((Array_14050D4E0*)pThis->aQueue, (const Entry_14050D4E0*)&tEvent);
}
