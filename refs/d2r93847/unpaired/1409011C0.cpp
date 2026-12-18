// Member returning by value: moves the handle out of the argument and hands it to the +0x08 member's 0x140900E70.
// Written from the disassembly.

struct sub_00000001409011C0_Handle
{
    sub_00000001409011C0_Handle(sub_00000001409011C0_Handle&& tOther) : nValue(tOther.nValue) { tOther.nValue = 0; }
    int nValue;
};

struct sub_00000001409011C0_Result
{
    sub_00000001409011C0_Result(const sub_00000001409011C0_Result& tOther);   // declared only: built in place
    void* aData[2];
};

struct sub_00000001409011C0_Inner
{
    sub_00000001409011C0_Result sub_0000000140900E70(sub_00000001409011C0_Handle tHandle);   // 0x0000000140900E70
};

struct sub_00000001409011C0_Self
{
    void* pVtable;                                   // +0x00
    sub_00000001409011C0_Inner tInner;               // +0x08

    sub_00000001409011C0_Result sub_00000001409011C0(sub_00000001409011C0_Handle& tHandle);
};

// 0x00000001409011C0
sub_00000001409011C0_Result sub_00000001409011C0_Self::sub_00000001409011C0(sub_00000001409011C0_Handle& tHandle)
{
    return tInner.sub_0000000140900E70(static_cast<sub_00000001409011C0_Handle&&>(tHandle));
}
