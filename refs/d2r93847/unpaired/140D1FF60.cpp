// D2R-only: a thread start routine that runs a callback, then frees its 16-byte block. Written from the disassembly.

struct Unk_140D1FF60
{
    void* pArg;                   // +0x00
    void (*pfnCallback)(void*);   // +0x08
};

extern "C" void _Cnd_do_broadcast_at_thread_exit();

void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140D1FF60
unsigned int sub_0000000140D1FF60(Unk_140D1FF60* pData)
{
    pData->pfnCallback(pData->pArg);
    _Cnd_do_broadcast_at_thread_exit();
    delete pData;
    return 0;
}
