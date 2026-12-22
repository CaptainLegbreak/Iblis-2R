struct sub_0000000141340DB0_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct Holder_141340DB0
{
    unsigned char aUnknown00[0x30];
    sub_0000000141340DB0_Entry* pState;     // 0x30
    unsigned char aUnknown38[0xE8];
    bool bActive;                           // 0x120

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

// 0x0000000141340DB0
bool sub_0000000141340DB0(const Holder_141340DB0* pHolder)
{
    return pHolder->bActive && !pHolder->IsEmpty();
}
