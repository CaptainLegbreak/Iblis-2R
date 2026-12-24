class IHandler_1412D4140
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void Handle(void* pValue);
};

struct State_1412D4140
{
    char pad_0000[0x38];            // 0x00
    void* pPending;                 // 0x38
    char pad_0040[0x28];            // 0x40
    void* pActive;                  // 0x68
    char pad_0070[0x30];            // 0x70
    char aHandler[0x38];            // 0xA0
    char pad_00D8[0x9];             // 0xD8
    bool bDone;                     // 0xD9
    char pad_00DA[0x6];             // 0xDA
    void* pValue;                   // 0xE0
};

struct Owner_1412D4140
{
    char pad_0000[0x8];             // 0x00
    State_1412D4140* pState;        // 0x08
};

// 0x00000001412D4140
void sub_00000001412D4140(Owner_1412D4140* pOwner)
{
    State_1412D4140* pState = pOwner->pState;
    if (pState->pActive)
    {
        reinterpret_cast<IHandler_1412D4140*>(pState->aHandler)->Handle(pState->pValue);
    }
    State_1412D4140* pAfter = pOwner->pState;
    pAfter->pPending = nullptr;
    pAfter->bDone = true;
}
