extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Inner_14132B360
{
    char aUnk00[0xA8];
    unsigned int nFlags;        // 0xA8
    char aUnkAC[0xCD];          // 0xAC
    unsigned char nValue;       // 0x179
};

struct Object_14132B360
{
    char aUnk00[0x28];
    Inner_14132B360* pInner;    // 0x28
};
struct Holder_14132B360
{
    Object_14132B360* pObject;  // 0x00
};

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

// Returns the inner record's byte; when its flag 4 is set and the checker exists, the calling thread is read first.
// 0x000000014132B360
unsigned char sub_000000014132B360(Holder_14132B360* pHolder)
{
    Object_14132B360* pObject = pHolder->pObject;
    Inner_14132B360* pInner = pObject->pInner;
    if (pInner && (bool)((pInner->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    return (*(Inner_14132B360* volatile*)&pObject->pInner)->nValue;   // volatile: the original reads the pointer again
}
