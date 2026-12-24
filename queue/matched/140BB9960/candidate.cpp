struct Subsystem_140BB4A30;

struct Manager
{
    char pad0[0x508578];
    Subsystem_140BB4A30* tSubsystem;   // 0x508578 (object, address passed)
};

struct State_140BB9960
{
    void* pVtbl;   // 0x00
    int nState;    // 0x08
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Obj;
void sub_0000000140BB4A30(Obj* o);   // 0x0000000140BB4A30

// 0x0000000140BB9960
void sub_0000000140BB9960(State_140BB9960* pThis)
{
    sub_0000000140BB4A30((Obj*)(&((Manager*)sub_0000000140B8B7B0())->tSubsystem));
    pThis->nState = pThis->nState != 4 ? 3 : 0;
}
