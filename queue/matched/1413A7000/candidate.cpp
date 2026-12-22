extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void sub_000000014005F130(void* pOwner);   // 0x000000014005F130
// iblis: differs this caller passes only the first argument

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Inner_1413A7000
{
    char aUnk00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char aUnkAC[0x180 - 0xAC];
    unsigned long long nLimit;              // 0x180
};
struct Owner_1413A7000
{
    char aUnk00[0x28];
    Inner_1413A7000* pInner;                // 0x28

    Inner_1413A7000* GetInner()
    { return [&]() -> Inner_1413A7000* {
        if (pInner && (bool)((pInner->nFlags >> 4) & 1) && g_0000000141EBD620)
            GetCurrentThreadId();
        return pInner;
    }(); }
};
struct Stream_1413A7000
{
    char aUnk00[0x28];
    char aLock[8];                          // 0x28
    unsigned long long nPosition;           // 0x30
};
struct State_1413A7000
{
    Owner_1413A7000* pOwner;                // 0x00
    char aUnk08[0x68 - 0x08];
    Stream_1413A7000* pStream;              // 0x68
};
struct Object_1413A7000
{
    char aUnk00[0x14];
    int nIndex;                             // 0x14
    State_1413A7000* pState;                // 0x18
};

// Returns 0 when the object has no index or its stream position is below the owner's limit, -1 otherwise; when the owner's
// flag 4 is set and the checker exists, the calling thread is read first.
// 0x00000001413A7000
int sub_00000001413A7000(Object_1413A7000* pObject)
{
    if (pObject->nIndex < 0)
        return 0;
    State_1413A7000* pState = pObject->pState;
    sub_000000014005F130(pState->pStream->aLock);
    return pState->pStream->nPosition < pState->pOwner->GetInner()->nLimit ? 0 : -1;
}
