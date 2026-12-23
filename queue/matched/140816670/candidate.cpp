struct Stream_1408165B0;
int sub_00000001408165B0(Stream_1408165B0* pStream, bool bRewind);   // 0x00000001408165B0

// 0x0000000140816670
int sub_0000000140816670(void* pThis, void* pArg)
{
    return sub_00000001408165B0((Stream_1408165B0*)pArg, true) ? 1000 : 0;
}
