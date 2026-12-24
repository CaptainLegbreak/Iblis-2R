struct Stream_1407A5490;
int sub_00000001407A5490(Stream_1407A5490* pStream, bool bRewind);   // 0x00000001407A5490

// 0x00000001407A5550
int sub_00000001407A5550(void* pThis, void* pArg)
{
    return sub_00000001407A5490((Stream_1407A5490*)pArg, true) ? 1000 : 0;
}
