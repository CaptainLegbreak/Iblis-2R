struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload);   // 0x0000000140A15F10
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
extern const char g_0000000141761918[];   // 0x0000000141761918

struct Object_1409C94B0
{
    ~Object_1409C94B0();   // 0x00000001409CA400
    const void* pVtbl;              // 0x00
    char pad08[0x1C0 - 0x08];
    void* aResources[3];            // 0x1C0
};


// Destructor: releases the three resources at +0x1C0 (kind 11) and clears them, then runs the base destructor.
// 0x00000001409C94B0
void sub_00000001409C94B0(Object_1409C94B0* pThis)
{
    pThis->pVtbl = g_0000000141761918;
    for (int i = 0; i < 3; i++)
    {
        if (pThis->aResources[i])
        {
            sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 11, pThis->aResources[i]);
            pThis->aResources[i] = 0;
        }
    }
    pThis->~Object_1409C94B0();
}
