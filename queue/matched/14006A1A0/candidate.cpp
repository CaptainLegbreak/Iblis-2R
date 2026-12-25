struct State_14006A1A0
{
    char aUnknown00[0x1C];
    int nIndex;                             // 0x1C
    char aUnknown20[0xC8 - 0x20];
    void* pTarget;                          // 0xC8
};

struct Object_14006A1A0
{
    char aUnknown00[0x88];
    State_14006A1A0* pState;                // 0x88
};

// Clears the state's target while no index is set.
// 0x000000014006A1A0
void sub_000000014006A1A0(Object_14006A1A0* pObject)
{
    if (pObject && pObject->pState && pObject->pState->nIndex < 0)
        pObject->pState->pTarget = nullptr;
}
