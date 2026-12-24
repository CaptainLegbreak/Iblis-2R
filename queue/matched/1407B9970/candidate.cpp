struct Delegate_1407B9970
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Vec_1407B9970
{
    float x = 0, y = 0, z = 0, w = 0;
};

// The 0xB4-byte component, as it is when added.
struct Component_1407B9970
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

    Component_1407B9970()
        : aValues(), n90(0), n94(0), b98(false), b99(false), b9A(false), n9C(0), nA0(0), nA4(0), bA8(false), bA9(true), nAA(-1), bAC(false), bB0(false)
    {
    }
};

struct Vector_1407B9970
{
    Component_1407B9970* pBegin;
    Component_1407B9970* pEnd;
    Component_1407B9970* pCapacity;

    void sub_00000001407C4250(Component_1407B9970&& tValue);   // 0x00000001407C4250
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_1407B9970
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1407B9970 tValues;           // 0x38
    Delegate_1407B9970* pBegin;         // 0x50
    Delegate_1407B9970* pEnd;           // 0x58
};

struct Registry_1407B9970
{
    Pool_1407B9970& Assure();   // 0x0000000140537E50
};

void sub_00000001404CAC50(Pool_1407B9970* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the component.
// 0x00000001407B9970
Component_1407B9970* sub_00000001407B9970(Registry_1407B9970* pRegistry, unsigned int nEntity)
{
    Pool_1407B9970* pPool = &pRegistry->Assure();
    // not original: the original's temporary takes 8 bytes more of the frame than the component; two unused ints stand in
    struct Padded : Component_1407B9970
    {
        int nExtra;
        int nExtra2;
        Padded() {}
    } tValue;
    pPool->tValues.sub_00000001407C4250(static_cast<Component_1407B9970&&>(tValue));
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1407B9970* pEnd = pPool->pEnd;
    for (Delegate_1407B9970* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
