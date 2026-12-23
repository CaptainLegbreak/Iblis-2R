struct sub_0000000140565F30_Unit;
struct Entry_14057BEF0;

struct sub_0000000140567FE0_Unit
{
    char pad0x00[0xD8];
    void* pUnkD8;                               // 0xD8
};

struct sub_0000000140567FE0_Target
{
    char pad0x00[0xA8];
    int nId;                                    // 0xA8
};

struct sub_0000000140567FE0_Pair
{
    sub_0000000140567FE0_Unit* pUnit;           // 0x00
    sub_0000000140567FE0_Target* pTarget;       // 0x08
};

struct sub_0000000140567FE0_Event
{
    int nType;                                  // 0x00
    void* pUnkD8;                               // 0x08
    sub_0000000140567FE0_Unit* pUnit;           // 0x10
    sub_0000000140567FE0_Target* pTarget;       // 0x18
    int nTargetId;                              // 0x20
    int nUnk24;
    void* aUnk28[11];
};

struct Array_14057BEF0;
void sub_000000014057BDF0(Array_14057BEF0* pThis, const Entry_14057BEF0* pEntry);   // 0x000000014057BDF0

// 0x0000000140567FE0
void sub_0000000140567FE0(char* pThis, sub_0000000140567FE0_Pair* pPair)
{
    sub_0000000140567FE0_Event tEvent;
    tEvent.pUnit = pPair->pUnit;
    tEvent.nType = 0xC;
    tEvent.pUnkD8 = tEvent.pUnit->pUnkD8;
    tEvent.pTarget = pPair->pTarget;
    tEvent.nTargetId = tEvent.pTarget->nId;
    sub_000000014057BDF0((Array_14057BEF0*)(pThis + 0x1010), (const Entry_14057BEF0*)((Entry_14057BEF0*)&tEvent));
}
