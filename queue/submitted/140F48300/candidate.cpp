// 0x0000000140F48300: resets the transform state to identity-like defaults, drops the held reference, then refreshes.

struct RefCounted_140F48300
{
    struct Vtbl
    {
        void (*Slot0)(RefCounted_140F48300* pThis);
        void (*Destroy)(RefCounted_140F48300* pThis);
    };
    Vtbl* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};

struct Vector_140F48300
{
    float x;
    float y;
    float z;
    float w;
};

struct Value_140F48300
{
    double fValue;
    bool bSet;
};

struct State_140F48300
{
    char unk0x00[0x60];
    RefCounted_140F48300* pHeld;            // 0x60
    void* pCurrent;                         // 0x68
    int nIndex;                             // 0x70
    char unk0x74[4];
    Vector_140F48300 tAxis;                 // 0x78
    Value_140F48300 tValue;                 // 0x88
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
struct Object_140F0A5F0;
void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

// 0x0000000140F48300
void sub_0000000140F48300(State_140F48300* pThis)
{
    pThis->pCurrent = nullptr;
    pThis->nIndex = 0;
    Vector_140F48300 tAxis;
    tAxis.x = 0.0f;
    tAxis.y = 0.0f;
    tAxis.z = 1.0f;
    Value_140F48300 tValue;
    tValue.fValue = 0.0;
    tValue.bSet = false;
    pThis->tAxis = tAxis;
    pThis->tValue = tValue;
    RefCounted_140F48300* pHeld = pThis->pHeld;
    if (pHeld)
    {
        pThis->pHeld = nullptr;
        if (_InterlockedExchangeAdd(&pHeld->nRefs, -1) == 1)
            pHeld->pVtbl->Destroy(pHeld);
    }
    sub_0000000140F0A5F0((Object_140F0A5F0*)pThis);
}
