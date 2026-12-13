// Runs the base step; when it succeeds, copies the value at +0x48 into the attached object's state.

struct AttachedState
{
    char unk0x00[0x18];         // 0x00
    int nValue;                 // 0x18
};

struct AttachedObject
{
    char unk0x000[0x248];       // 0x000
    AttachedState* pState;      // 0x248
};

struct StepOwner
{
    char unk0x000[0x48];        // 0x000
    int nValue;                 // 0x048
    char unk0x04C[0x4B8 - 0x4C];
    AttachedObject* pAttached;  // 0x4B8
};

int sub_0000000140DE12E0(StepOwner* pOwner);   // 0x0000000140DE12E0

// 0x0000000140DE7F30
int sub_0000000140DE7F30(StepOwner* pOwner)
{
    const int nResult = sub_0000000140DE12E0(pOwner);
    if (nResult)
    {
        return nResult;
    }

    if (pOwner->pAttached)
    {
        pOwner->pAttached->pState->nValue = pOwner->nValue;
    }

    return 0;
}
