struct Result_141321F90
{
    char aData[0x20];
};
struct Source_141321F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Read(void* pA, void* pB, Result_141321F90* pResult);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
void sub_0000000141322910(void* pTarget, Result_141321F90* pResult);   // 0x0000000141322910

// Reads the 0x20 bytes for the two keys and passes them on.
// 0x0000000141321F90
void sub_0000000141321F90(void* pTarget, void* pA, void* pB)
{
    Result_141321F90 tResult;
    g_0000000141D21388->Read(pA, pB, &tResult);
    sub_0000000141322910(pTarget, &tResult);
}
