struct State_140363700
{
    unsigned int nFlags;     // 0x00
    char pad4[0x64 - 4];
    int nMarked;             // 0x64
};

void* Weapon(void* pObject);   // 0x000000014023B720
struct Unit;
bool sub_000000014028FC10(Unit* pUnit, Unit* pItem);   // 0x000000014028FC10
void sub_0000000140363F40(void* pContext, void* pObject, bool bMatched);   // 0x0000000140363F40

// Sets flag 0x10000 on the state, checks the object against its owner (marking the state when it matches), then
// carries on with the result.
// 0x0000000140363700
void sub_0000000140363700(void* pContext, void* pObject, State_140363700* pState)
{
    bool bMatched = false;
    void* pOwner = Weapon(pObject);
    pState->nFlags |= 0x10000;
    if (sub_000000014028FC10((Unit*)pObject, (Unit*)pOwner))
    {
        pState->nMarked = 1;
        bMatched = true;
    }
    sub_0000000140363F40(pContext, pObject, bMatched);
}
