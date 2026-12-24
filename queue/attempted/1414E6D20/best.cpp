extern "C" void sub_00000001414E6D40(void* pExceptionRecord, void* pEstablisherFrame, int nFlags, unsigned long long nMagic); // 0x00000001414E6D40

// 0x00000001414E6D20
extern "C" void sub_00000001414E6D20(void* pExceptionRecord, void* pEstablisherFrame, int nFlags)
{
    sub_00000001414E6D40(pExceptionRecord, pEstablisherFrame, nFlags, 0x19930520);
}
