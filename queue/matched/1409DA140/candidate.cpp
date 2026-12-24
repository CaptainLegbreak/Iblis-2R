struct First_1409DA140
{
    virtual void Slot0();
    char pad8[0x18];
};

struct Second_1409DA140
{
    virtual void Handle(int nA, int nB, int nC, int nD, void* pE);
    char pad8[0x70];
    void* pContext;   // 0x78
};

struct Object_1409DA140 : First_1409DA140, Second_1409DA140
{
    void Handle(int nA, int nB, int nC, int nD, void* pE) override;
    void Dispatch(void* pContext, int nA, int nB, int nC, int nD, void* pE);   // 0x00000001409E4E60
};

// 0x00000001409DA140
void Object_1409DA140::Handle(int nA, int nB, int nC, int nD, void* pE)
{
    Dispatch(pContext, nA, nB, nC, nD, pE);
}
