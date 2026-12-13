struct sub_00000001409DB7F0_Table
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* (*pGetBuiltin)(unsigned int nIndex);      // 0x28
};

struct sub_00000001409DB7F0_State
{
    char pad0x000[0x4D8];
    unsigned short* pIndices;                       // 0x4D8
    char pad0x4E0[0xE0];
    unsigned int nExtraCount;                       // 0x5C0
    char pad0x5C4[4];
    void** ppExtra;                                 // 0x5C8
    char pad0x5D0[0xB10];
    sub_00000001409DB7F0_Table* pBuiltins;          // 0x10E0
};

struct sub_00000001409DB7F0_Owner
{
    char pad0x000[0x3A8];
    sub_00000001409DB7F0_State* pState;             // 0x3A8
};

inline void* GetExtra(sub_00000001409DB7F0_State* pState, unsigned int nIndex)
{
    if (nIndex >= pState->nExtraCount)
        return nullptr;
    return pState->ppExtra[nIndex];
}

inline void* GetBuiltin(sub_00000001409DB7F0_State* pState, unsigned int nIndex)
{
    if (!pState->pBuiltins)
        return nullptr;
    return pState->pBuiltins->pGetBuiltin(nIndex);
}

// 0x00000001409DB7F0
void* sub_00000001409DB7F0(sub_00000001409DB7F0_Owner* pOwner, unsigned int nId)
{
    sub_00000001409DB7F0_State* pState = pOwner->pState;
    unsigned int nIndex = pState->pIndices[nId];
    if (nIndex == 0xFFFF)
        return nullptr;
    if (nIndex > 0x186)
        return GetExtra(pState, nIndex - 0x187);
    return GetBuiltin(pState, nIndex);
}
