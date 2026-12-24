struct sub_00000001404F74E0_Unit;
struct Entry_14050D4E0;

struct sub_00000001404F95C0_Unit
{
    char pad0x00[0xD8];
    void* pUnkD8;                               // 0xD8
};

struct sub_00000001404F95C0_Target
{
    char pad0x00[0xA8];
    int nId;                                    // 0xA8
};

struct sub_00000001404F95C0_Pair
{
    sub_00000001404F95C0_Unit* pUnit;           // 0x00
    sub_00000001404F95C0_Target* pTarget;       // 0x08
};

struct sub_00000001404F95C0_Event
{
    int nType;                                  // 0x00
    void* pUnkD8;                               // 0x08
    sub_00000001404F95C0_Unit* pUnit;           // 0x10
    sub_00000001404F95C0_Target* pTarget;       // 0x18
    int nTargetId;                              // 0x20
    int nUnk24;
    void* aUnk28[11];
};

struct Array_14050D4E0;
void sub_000000014050D3E0(Array_14050D4E0* pThis, const Entry_14050D4E0* pEntry);   // 0x000000014050D3E0

// 0x00000001404F95C0
void sub_00000001404F95C0(char* pThis, sub_00000001404F95C0_Pair* pPair)
{
    sub_00000001404F95C0_Event tEvent;
    tEvent.pUnit = pPair->pUnit;
    tEvent.nType = 0xC;
    tEvent.pUnkD8 = tEvent.pUnit->pUnkD8;
    tEvent.pTarget = pPair->pTarget;
    tEvent.nTargetId = tEvent.pTarget->nId;
    sub_000000014050D3E0((Array_14050D4E0*)(pThis + 0x1010), (const Entry_14050D4E0*)((Entry_14050D4E0*)&tEvent));
}
