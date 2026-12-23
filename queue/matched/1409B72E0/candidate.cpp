
#include <cstring>

struct Animator_140919F20;
struct Bone_140919F20;
void sub_0000000140919F20(Animator_140919F20* pAnimator, unsigned int nTrack, Bone_140919F20* pFirst, Bone_140919F20* pSecond, int nMax);   // 0x0000000140919F20

struct Buffer_1409B72E0
{
    void* pVtbl;
    unsigned char* pData;   // 0x08
};

struct Context_1409B72E0
{
    void* pVtbl;
    void** ppDevice;        // 0x08
    int* pFormat;           // 0x10
    bool* pEnabled;         // 0x18
};

// Fills both 0x3000-byte halves of the buffer from the device, or clears them when disabled.
// 0x00000001409B72E0
void sub_00000001409B72E0(Context_1409B72E0* pContext, Buffer_1409B72E0** ppBuffer)
{
    unsigned char* pData = (*ppBuffer)->pData;
    if (*pContext->pEnabled)
        sub_0000000140919F20((Animator_140919F20*)(*pContext->ppDevice), *pContext->pFormat, (Bone_140919F20*)pData, (Bone_140919F20*)(pData + 0x3000), 0x100);
    else
        memset(pData, 0, 0x6000);
}
