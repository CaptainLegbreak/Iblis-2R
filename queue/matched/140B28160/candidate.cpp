typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Buffers_140B28160
{
    void* apBuffers[12];
};

// 0x0000000140B28160
void sub_0000000140B28160(Buffers_140B28160* pThis)
{
    gpfn_00000001418A86E8(pThis->apBuffers[0]);
    gpfn_00000001418A86E8(pThis->apBuffers[1]);
    gpfn_00000001418A86E8(pThis->apBuffers[2]);
    gpfn_00000001418A86E8(pThis->apBuffers[3]);
    gpfn_00000001418A86E8(pThis->apBuffers[4]);
    gpfn_00000001418A86E8(pThis->apBuffers[5]);
    gpfn_00000001418A86E8(pThis->apBuffers[6]);
    gpfn_00000001418A86E8(pThis->apBuffers[7]);
    gpfn_00000001418A86E8(pThis->apBuffers[8]);
    gpfn_00000001418A86E8(pThis->apBuffers[9]);
    gpfn_00000001418A86E8(pThis->apBuffers[10]);
    gpfn_00000001418A86E8(pThis->apBuffers[11]);
}
