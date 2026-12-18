// Forwarder through slot 11 of the global object 0x1435621A0, the arguments reordered (6th, 5th, 2nd, 3rd, 4th).
// Written from the disassembly.

struct sub_0000000141216DC0_Object;

struct sub_0000000141216DC0_ObjectVTable
{
    void* aUnknown[11];
    void (*pfCall)(sub_0000000141216DC0_Object* pThis, void* pSixth, void* pFifth, void* pSecond, void* pThird, void* pFourth);   // +0x58
};

struct sub_0000000141216DC0_Object
{
    const sub_0000000141216DC0_ObjectVTable* pVTable;
};

extern sub_0000000141216DC0_Object* g_00000001435621A0;   // 0x00000001435621A0

// 0x0000000141216DC0
void sub_0000000141216DC0(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth, void* pSixth)
{
    g_00000001435621A0->pVTable->pfCall(g_00000001435621A0, pSixth, pFifth, pSecond, pThird, pFourth);
}
