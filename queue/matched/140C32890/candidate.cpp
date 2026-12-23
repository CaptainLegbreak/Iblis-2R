char* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Owner_140C2F9F0
{
    void sub_0000000140C2F9F0();   // 0x0000000140C2F9F0
};

struct sub_0000000140C32890Strc
{
    void* pUnk0;
    int nState;
};

// 0x0000000140C32890
void sub_0000000140C32890(sub_0000000140C32890Strc* p)
{
    ((Owner_140C2F9F0*)(sub_0000000140C062C0() + 0x508578))->sub_0000000140C2F9F0();
    p->nState = 3;
}
