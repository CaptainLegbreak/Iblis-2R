typedef unsigned long long size_t;
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

struct String_1412DD230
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
            sub_0000000140752EC0(pPtr, nRes + 1);
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
};

struct Deque_1412DD230
{
    void* unk00;                            // 0x00
    char pad8[0x20];
};

struct Object_1412DC1D0
{
    char pad0[0x28];
    Deque_1412DD230 tDeque;                 // 0x28
    String_1412DD230 tString50;             // 0x50
    char pad70[0x28];
    String_1412DD230 tString98;             // 0x98
};

void sub_00000001412DD190(void* pThis);   // 0x00000001412DD190
void sub_00000001412DD230(Deque_1412DD230* pDeque);   // 0x00000001412DD230

// 0x00000001412DC1D0
void sub_00000001412DC1D0(Object_1412DC1D0* pThis)
{
    pThis->tString98.Destroy();
    pThis->tString50.Destroy();
    sub_00000001412DD230(&pThis->tDeque);
    void* pProxy = pThis->tDeque.unk00;
    pThis->tDeque.unk00 = nullptr;
    sub_0000000140752EC0(pProxy, 0x10);
    sub_00000001412DD190(pThis);
}
