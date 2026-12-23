struct Subsystem_140C2F990;

struct Manager
{
    char pad0[0x508578];
    Subsystem_140C2F990* tSubsystem;   // 0x508578 (object, address passed)
};

struct State_140C34970
{
    void* pVtbl;   // 0x00
    int nState;    // 0x08
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Obj;
void sub_0000000140C2F990(Obj* o);   // 0x0000000140C2F990

// 0x0000000140C34970
void sub_0000000140C34970(State_140C34970* pThis)
{
    sub_0000000140C2F990((Obj*)(&((Manager*)sub_0000000140C062C0())->tSubsystem));
    pThis->nState = pThis->nState != 4 ? 3 : 0;
}
