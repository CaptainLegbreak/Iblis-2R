// Objects.cpp: runs 0x14050E920 on the context, then 0x140491910 on its unit at +0x08 with 1.

struct D2UnitStrc;

struct sub_000000014050EAC0_Context
{
    void* pGame;                                     // +0x00
    D2UnitStrc* pUnit;                               // +0x08
};

void sub_000000014050E920(sub_000000014050EAC0_Context* pContext);   // 0x000000014050E920
void sub_0000000140491910(D2UnitStrc* pUnit, unsigned char nValue);   // 0x0000000140491910

// 0x000000014050EAC0
void sub_000000014050EAC0(sub_000000014050EAC0_Context* pContext)
{
    sub_000000014050E920(pContext);
    sub_0000000140491910(pContext->pUnit, 1);
}
