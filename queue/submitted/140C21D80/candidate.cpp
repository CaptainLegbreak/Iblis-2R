// 0x0000000140C21D80  passes the network state's handle on, logging an unhandled state and passing -1
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct Record140C22830
{
    char _unk0x00[0x20];
    void* pKey;
};
Record140C22830* sub_0000000140C21D00(void* pThis);   // 0x0000000140C21D00
void sub_0000000140C3AC60(void* pHandle);   // 0x0000000140C3AC60

// 0x0000000140C21D80
void sub_0000000140C21D80(void* pThis, int nState)
{
    void* pHandle = (void*)-1;
    Record140C22830* pRecord = sub_0000000140C21D00(pThis);
    if (pRecord)
        pHandle = pRecord->pKey;
    else
        sub_0000000140BD1C10("\"NetworkStateManager\"", 4, "<>", 0, "GetStateHandle -- Unhandled Network State: %d", nState);
    sub_0000000140C3AC60(pHandle);
}
