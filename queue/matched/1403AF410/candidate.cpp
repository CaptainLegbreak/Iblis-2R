struct State_1403AF410
{
    unsigned int nFlags;     // 0x00
    char pad4[0x64 - 4];
    int nMarked;             // 0x64
};

void* sub_00000001402826C0(void* pObject);   // 0x00000001402826C0
bool sub_00000001402D78F0(void* pObject, void* pOwner);   // 0x00000001402D78F0
void sub_00000001403AFC50(void* pContext, void* pObject, bool bMatched);   // 0x00000001403AFC50

// Sets flag 0x10000 on the state, checks the object against its owner (marking the state when it matches), then
// carries on with the result.
// 0x00000001403AF410
void sub_00000001403AF410(void* pContext, void* pObject, State_1403AF410* pState)
{
    bool bMatched = false;
    void* pOwner = sub_00000001402826C0(pObject);
    pState->nFlags |= 0x10000;
    if (sub_00000001402D78F0(pObject, pOwner))
    {
        pState->nMarked = 1;
        bMatched = true;
    }
    sub_00000001403AFC50(pContext, pObject, bMatched);
}
