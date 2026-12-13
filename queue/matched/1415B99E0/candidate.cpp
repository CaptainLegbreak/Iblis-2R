// Destroys an optional global object: if its engaged flag is set, call the first virtual (destructor, no delete), then clear the flag.
struct Unk1415B99E0 { void (**pVtbl)(Unk1415B99E0*, unsigned int); };
extern Unk1415B99E0 g_0000000142067AE8;   // 0x0000000142067AE8
extern bool g_0000000142067AF8;   // 0x0000000142067AF8

// 0x00000001415B99E0
void sub_00000001415B99E0()
{
    if (g_0000000142067AF8)
        g_0000000142067AE8.pVtbl[0](&g_0000000142067AE8, 0);
    g_0000000142067AF8 = false;
}
