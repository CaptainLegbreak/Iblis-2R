// Member forwarder returning by value: passes its arguments on to the member 0x140A94160. Written from the
// disassembly.

struct sub_0000000140A919A0_Result
{
    sub_0000000140A919A0_Result(const sub_0000000140A919A0_Result& tOther);   // declared only: built in place
    void* aData[2];
};

struct sub_0000000140A919A0_Self
{
    sub_0000000140A919A0_Result sub_0000000140A94160(void* pFirst, void* pSecond, float fValue, bool bFlag);   // 0x0000000140A94160
    sub_0000000140A919A0_Result sub_0000000140A919A0(void* pFirst, void* pSecond, float fValue, bool bFlag);
};

// 0x0000000140A919A0
sub_0000000140A919A0_Result sub_0000000140A919A0_Self::sub_0000000140A919A0(void* pFirst, void* pSecond, float fValue, bool bFlag)
{
    return sub_0000000140A94160(pFirst, pSecond, fValue, bFlag);
}
