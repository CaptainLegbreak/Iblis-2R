struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern const char g_00000001416748C0[];   // 0x00000001416748C0

struct Object_1409568A0
{
    ~Object_1409568A0();   // 0x00000001409577F0
    const void* pVtbl;              // 0x00
    char pad08[0x1C0 - 0x08];
    void* aResources[3];            // 0x1C0
};


// Destructor: releases the three resources at +0x1C0 (kind 11) and clears them, then runs the base destructor.
// 0x000000014095C950
void sub_000000014095C950(Object_1409568A0* pThis)
{
    pThis->pVtbl = g_00000001416748C0;
    for (int i = 0; i < 3; i++)
    {
        if (pThis->aResources[i])
        {
            sub_00000001409A3300(&g_0000000141C1D818, 11, pThis->aResources[i]);
            pThis->aResources[i] = 0;
        }
    }
    pThis->~Object_1409568A0();
}
