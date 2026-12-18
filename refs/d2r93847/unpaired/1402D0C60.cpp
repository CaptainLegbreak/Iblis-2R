// BVT character-creation helper: when the check at 0x140077D80 fails and the flag at +8 is clear, calls
// 0x1402D37C0 with 1.

struct sub_00000001402D0C60_Context
{
    void* pUnk00;
    bool bUnk08;
};

bool sub_0000000140077D80();   // 0x0000000140077D80
void sub_00000001402D37C0(int nValue);   // 0x00000001402D37C0

// 0x00000001402D0C60
void sub_00000001402D0C60(sub_00000001402D0C60_Context* pContext)
{
    if (!sub_0000000140077D80() && !pContext->bUnk08)
    {
        sub_00000001402D37C0(1);
    }
}
