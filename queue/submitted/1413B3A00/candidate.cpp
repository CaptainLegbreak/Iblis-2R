// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct IObject
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
extern IObject* g_0000000141E10798;   // 0x0000000141E10798
void sub_00000001413E4050();   // 0x00000001413E4050

// 0x00000001413B3A00
void* sub_00000001413B3A00(void* pUnused, void* pOut)
{
    if (!g_0000000141E10798)
        sub_00000001413E4050();
    g_0000000141E10798->Get(pOut);
    return pOut;
}
