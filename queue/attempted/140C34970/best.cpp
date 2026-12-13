struct Subsystem_140C2F990;

struct Context_140C062C0
{
    char pad0[0x508578];
    Subsystem_140C2F990* tSubsystem;   // 0x508578 (object, address passed)
};

struct State_140C34970
{
    void* pVtbl;   // 0x00
    int nState;    // 0x08
};

Context_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C2F990(void* pSubsystem);   // 0x0000000140C2F990

// 0x0000000140C34970
void sub_0000000140C34970(State_140C34970* pThis)
{
    sub_0000000140C2F990(&sub_0000000140C062C0()->tSubsystem);
    pThis->nState = pThis->nState != 4 ? 3 : 0;
}
