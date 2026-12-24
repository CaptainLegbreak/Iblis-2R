extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Inner_1413105C0
{
    char aUnk00[0xA8];
    unsigned int nFlags;        // 0xA8
    char aUnkAC[0xCD];          // 0xAC
    unsigned char nValue;       // 0x179
};

struct Object_1413105C0
{
    char aUnk00[0x118];
    Inner_1413105C0* pInner;    // 0x118
};

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

// Returns the inner record's byte; when its flag 4 is set and the checker exists, the calling thread is read first.
// 0x00000001413105C0
unsigned char sub_00000001413105C0(Object_1413105C0* pObject)
{
    Inner_1413105C0* pInner = pObject->pInner;
    if (pInner && (bool)((pInner->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    return pObject->pInner->nValue;
}
