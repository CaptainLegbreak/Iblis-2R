struct sub_00000001404F74E0_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_00000001404F7170_Source
{
    sub_00000001404F74E0_Unit* pUnit;   // +0x00
    int nIndex;                         // +0x08
    int nSubIndex;                      // +0x0C
};

struct Entry_14050D4E0
{
    int nType;                           // +0x00
    void* pData;                         // +0x08
    sub_00000001404F74E0_Unit* pUnit;    // +0x10
    int nIndex;                          // +0x18
    int nSubIndex;                       // +0x1C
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

struct sub_00000001404F7170_Dispatcher
{
    char unk0x00[0x1010];
    char aQueue[0x8];   // +0x1010
};

struct Array_14050D4E0;
void sub_000000014050D3E0(Array_14050D4E0* pThis, const Entry_14050D4E0* pEntry);   // 0x000000014050D3E0

// 0x00000001404F7170
void sub_00000001404F7170(sub_00000001404F7170_Dispatcher* pDispatcher, sub_00000001404F7170_Source* pSource)
{
    Entry_14050D4E0 tEvent;
    tEvent.pUnit = pSource->pUnit;
    tEvent.nType = 4;
    tEvent.pData = pSource->pUnit->pData;
    tEvent.nSubIndex = pSource->nSubIndex;
    tEvent.nIndex = pSource->nIndex;
    sub_000000014050D3E0((Array_14050D4E0*)pDispatcher->aQueue, (const Entry_14050D4E0*)&tEvent);
}
