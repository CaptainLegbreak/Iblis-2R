// 0x0000000140EC3FD0: resets the transform state to identity-like defaults, drops the held reference, then refreshes.

struct RefCounted_140EC3FD0
{
    struct Vtbl
    {
        void (*Slot0)(RefCounted_140EC3FD0* pThis);
        void (*Destroy)(RefCounted_140EC3FD0* pThis);
    };
    Vtbl* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};

struct Vector_140EC3FD0
{
    float x;
    float y;
    float z;
    float w;
};

struct Value_140EC3FD0
{
    double fValue;
    bool bSet;
};

struct State_140EC3FD0
{
    char unk0x00[0x60];
    RefCounted_140EC3FD0* pHeld;            // 0x60
    void* pCurrent;                         // 0x68
    int nIndex;                             // 0x70
    char unk0x74[4];
    Vector_140EC3FD0 tAxis;                 // 0x78
    Value_140EC3FD0 tValue;                 // 0x88
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
struct Object_140E862C0;
void sub_0000000140E862C0(Object_140E862C0* pThis);   // 0x0000000140E862C0

// 0x0000000140EC3FD0
void sub_0000000140EC3FD0(State_140EC3FD0* pThis)
{
    pThis->pCurrent = nullptr;
    pThis->nIndex = 0;
    Vector_140EC3FD0 tAxis;
    tAxis.x = 0.0f;
    tAxis.y = 0.0f;
    tAxis.z = 1.0f;
    Value_140EC3FD0 tValue;
    tValue.fValue = 0.0;
    tValue.bSet = false;
    pThis->tAxis = tAxis;
    pThis->tValue = tValue;
    RefCounted_140EC3FD0* pHeld = pThis->pHeld;
    if (pHeld)
    {
        pThis->pHeld = nullptr;
        if (_InterlockedExchangeAdd(&pHeld->nRefs, -1) == 1)
            pHeld->pVtbl->Destroy(pHeld);
    }
    sub_0000000140E862C0((Object_140E862C0*)pThis);
}
