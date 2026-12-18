// Member returning by value through the object's virtual slot 3 with the same arguments. Written from the
// disassembly.

struct sub_0000000141C298B0_Result
{
    sub_0000000141C298B0_Result(const sub_0000000141C298B0_Result& tOther);   // declared only: built in place
    void* aData[2];
};

struct sub_0000000141C298B0_Self
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual sub_0000000141C298B0_Result Virtual3(void* pFirst, void* pSecond, void* pThird, void* pFourth);

    sub_0000000141C298B0_Result sub_0000000141C298B0(void* pFirst, void* pSecond, void* pThird, void* pFourth);
};

// 0x0000000141C298B0
sub_0000000141C298B0_Result sub_0000000141C298B0_Self::sub_0000000141C298B0(void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    return Virtual3(pFirst, pSecond, pThird, pFourth);
}
