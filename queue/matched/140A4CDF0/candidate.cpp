struct First_140A4CDF0
{
    virtual void Slot0();
    char pad8[0x18];
};

struct Second_140A4CDF0
{
    virtual void Handle(int nA, int nB, int nC, int nD, void* pE);
    char pad8[0x70];
    void* pContext;   // 0x78
};

struct Object_140A4CDF0 : First_140A4CDF0, Second_140A4CDF0
{
    void Handle(int nA, int nB, int nC, int nD, void* pE) override;
    void Dispatch(void* pContext, int nA, int nB, int nC, int nD, void* pE);   // 0x0000000140A57A90
};

// 0x0000000140A4CDF0
void Object_140A4CDF0::Handle(int nA, int nB, int nC, int nD, void* pE)
{
    Dispatch(pContext, nA, nB, nC, nD, pE);
}
