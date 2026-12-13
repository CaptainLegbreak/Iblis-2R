extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Inner_14139F420
{
    char aUnk00[0xA8];
    unsigned int nFlags;        // 0xA8
    char aUnkAC[0xCD];          // 0xAC
    unsigned char nValue;       // 0x179
};

struct Object_14139F420
{
    char aUnk00[0x118];
    Inner_14139F420* pInner;    // 0x118
};

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

// Returns the inner record's byte; when its flag 4 is set and the checker exists, the calling thread is read first.
// 0x000000014139F420
unsigned char sub_000000014139F420(Object_14139F420* pObject)
{
    Inner_14139F420* pInner = pObject->pInner;
    if (pInner && (bool)((pInner->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    return pObject->pInner->nValue;
}
