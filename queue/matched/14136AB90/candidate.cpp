typedef unsigned long long size_t;
void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

struct String_14136BBF0
{
    union
    {
        char aBuf[16];
        char* pPtr;
    };
    size_t nSize;                           // 0x10
    size_t nRes;                            // 0x18

    __forceinline void Destroy()
    {
        if (nRes >= 16)
            sub_00000001407C3A90(pPtr, nRes + 1);
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
};

struct Deque_14136BBF0
{
    void* unk00;                            // 0x00
    char pad8[0x20];
};

struct Object_14136AB90
{
    char pad0[0x28];
    Deque_14136BBF0 tDeque;                 // 0x28
    String_14136BBF0 tString50;             // 0x50
    char pad70[0x28];
    String_14136BBF0 tString98;             // 0x98
};

void sub_000000014136BB50(void* pThis);   // 0x000000014136BB50
void sub_000000014136BBF0(Deque_14136BBF0* pDeque);   // 0x000000014136BBF0

// 0x000000014136AB90
void sub_000000014136AB90(Object_14136AB90* pThis)
{
    pThis->tString98.Destroy();
    pThis->tString50.Destroy();
    sub_000000014136BBF0(&pThis->tDeque);
    void* pProxy = pThis->tDeque.unk00;
    pThis->tDeque.unk00 = nullptr;
    sub_00000001407C3A90(pProxy, 0x10);
    sub_000000014136BB50(pThis);
}
