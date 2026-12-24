struct sub_00000001412BA310_Entry
{
    unsigned char aUnknown00[8];
    volatile int nValue;
};

struct Holder_1412BA310
{
    unsigned char aUnknown00[0x30];
    sub_00000001412BA310_Entry* pState;     // 0x30
    unsigned char aUnknown38[0xE8];
    bool bActive;                           // 0x120

    bool IsEmpty() const
    {
        return pState != nullptr ? pState->nValue == 0 : true;
    }
};

// 0x00000001412BA310
bool sub_00000001412BA310(const Holder_1412BA310* pHolder)
{
    return pHolder->bActive && !pHolder->IsEmpty();
}
