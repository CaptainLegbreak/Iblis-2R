struct Mat4_140B49830
{
    float m[16];
};

struct Vec4_140B49830
{
    float v[4];
};

void sub_0000000140B397E0();   // 0x0000000140B397E0
void sub_0000000140B498E0();   // 0x0000000140B498E0

class Queue_140B49830
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfnTask)(), void* pContext);
};

struct Device_140B49830
{
    char pad000[0xA00];
    Queue_140B49830* pQueue;                // 0xA00
};

struct Job_140B49830
{
    char pad00[0x10];
    Device_140B49830* pDevice;              // 0x10
    char pad18[0x30];
    bool bPending;                          // 0x48
    char pad49[0xF];
    Mat4_140B49830 tTransform;              // 0x58
    Vec4_140B49830 tColor;                  // 0x98
    void* pA8;                              // 0xA8
    void* pB0;                              // 0xB0
    void* pB8;                              // 0xB8
    void* pC0;                              // 0xC0
    void (*pfnDone)();                      // 0xC8
    int nD0;                                // 0xD0
    void* pD8;                              // 0xD8
};

// Fills in the job and posts it to the device's queue (the queue calls 0x140B498E0 with the job).
// 0x0000000140B49830
void sub_0000000140B49830(Job_140B49830* pThis, const Mat4_140B49830* pTransform, const Vec4_140B49830* pColor,
    void* pA8, void** ppB0, void** ppB8, void* pC0, void* pUnused, int nD0, void* pD8)
{
    pThis->tTransform = *pTransform;
    pThis->tColor = *pColor;
    pThis->pA8 = pA8;
    pThis->pB0 = *ppB0;
    pThis->pB8 = *ppB8;
    if (pC0)
        pThis->pC0 = pC0;
    pThis->bPending = true;
    pThis->pfnDone = sub_0000000140B397E0;
    pThis->nD0 = nD0;
    pThis->pD8 = pD8;
    pThis->pDevice->pQueue->Post(sub_0000000140B498E0, pThis);
}
