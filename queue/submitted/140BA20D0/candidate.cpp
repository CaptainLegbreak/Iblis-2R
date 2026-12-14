typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Buffers_140BA20D0
{
    void* apBuffers[12];
};

// 0x0000000140BA20D0
void sub_0000000140BA20D0(Buffers_140BA20D0* pThis)
{
    gpfn_0000000141997548(pThis->apBuffers[0]);
    gpfn_0000000141997548(pThis->apBuffers[1]);
    gpfn_0000000141997548(pThis->apBuffers[2]);
    gpfn_0000000141997548(pThis->apBuffers[3]);
    gpfn_0000000141997548(pThis->apBuffers[4]);
    gpfn_0000000141997548(pThis->apBuffers[5]);
    gpfn_0000000141997548(pThis->apBuffers[6]);
    gpfn_0000000141997548(pThis->apBuffers[7]);
    gpfn_0000000141997548(pThis->apBuffers[8]);
    gpfn_0000000141997548(pThis->apBuffers[9]);
    gpfn_0000000141997548(pThis->apBuffers[10]);
    gpfn_0000000141997548(pThis->apBuffers[11]);
}
