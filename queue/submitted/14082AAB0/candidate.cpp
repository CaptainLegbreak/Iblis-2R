struct Delegate_14082AAB0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Vec_14082AAB0
{
    float x = 0, y = 0, z = 0, w = 0;
};

// The 0xB4-byte component, as it is when added.
struct Component_14082AAB0
{
    float aValues[36];                  // 0x00
    int n90;                            // 0x90
    int n94;                            // 0x94
    bool b98;                           // 0x98
    bool b99;                           // 0x99
    bool b9A;                           // 0x9A
    int n9C;                            // 0x9C
    int nA0;                            // 0xA0
    int nA4;                            // 0xA4
    bool bA8;                           // 0xA8
    bool bA9;                           // 0xA9
    short nAA;                          // 0xAA
    bool bAC;                           // 0xAC
    __declspec(align(4)) bool bB0;      // 0xB0

    Component_14082AAB0()
        : aValues(), n90(0), n94(0), b98(false), b99(false), b9A(false), n9C(0), nA0(0), nA4(0), bA8(false), bA9(true), nAA(-1), bAC(false), bB0(false)
    {
    }
};

struct Vector_14082AAB0
{
    Component_14082AAB0* pBegin;
    Component_14082AAB0* pEnd;
    Component_14082AAB0* pCapacity;

    void sub_0000000140835410(Component_14082AAB0&& tValue);   // 0x0000000140835410
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_14082AAB0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14082AAB0 tValues;           // 0x38
    Delegate_14082AAB0* pBegin;         // 0x50
    Delegate_14082AAB0* pEnd;           // 0x58
};

struct Registry_14082AAB0
{
    Pool_14082AAB0& Assure();   // 0x00000001405A6780
};

void sub_00000001405394F0(Pool_14082AAB0* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the component.
// 0x000000014082AAB0
Component_14082AAB0* sub_000000014082AAB0(Registry_14082AAB0* pRegistry, unsigned int nEntity)
{
    Pool_14082AAB0* pPool = &pRegistry->Assure();
    // not original: the original's temporary takes 8 bytes more of the frame than the component; two unused ints stand in
    struct Padded : Component_14082AAB0
    {
        int nExtra;
        int nExtra2;
        Padded() {}
    } tValue;
    pPool->tValues.sub_0000000140835410(static_cast<Component_14082AAB0&&>(tValue));
    sub_00000001405394F0(pPool, nEntity);
    Delegate_14082AAB0* pEnd = pPool->pEnd;
    for (Delegate_14082AAB0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
