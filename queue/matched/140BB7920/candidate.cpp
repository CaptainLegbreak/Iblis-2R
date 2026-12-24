char* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Owner_140BB4A90
{
    void sub_0000000140BB4A90();   // 0x0000000140BB4A90
};

struct sub_0000000140BB7920Strc
{
    void* pUnk0;
    int nState;
};

// 0x0000000140BB7920
void sub_0000000140BB7920(sub_0000000140BB7920Strc* p)
{
    ((Owner_140BB4A90*)(sub_0000000140B8B7B0() + 0x508578))->sub_0000000140BB4A90();
    p->nState = 3;
}
