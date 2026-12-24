extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Inner_1412A4DB0
{
    char aUnk00[0xA8];
    unsigned int nFlags;        // 0xA8
    char aUnkAC[0xCD];          // 0xAC
    unsigned char nValue;       // 0x179
};

struct Object_1412A4DB0
{
    char aUnk00[0x28];
    Inner_1412A4DB0* pInner;    // 0x28
};
struct Holder_1412A4DB0
{
    Object_1412A4DB0* pObject;  // 0x00
};

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

// Returns the inner record's byte; when its flag 4 is set and the checker exists, the calling thread is read first.
// 0x00000001412A4DB0
unsigned char sub_00000001412A4DB0(Holder_1412A4DB0* pHolder)
{
    Object_1412A4DB0* pObject = pHolder->pObject;
    Inner_1412A4DB0* pInner = pObject->pInner;
    if (pInner && (bool)((pInner->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    return (*(Inner_1412A4DB0* volatile*)&pObject->pInner)->nValue;   // volatile: the original reads the pointer again
}
