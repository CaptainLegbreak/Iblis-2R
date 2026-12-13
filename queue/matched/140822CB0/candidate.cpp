int sub_00000001400649E0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, ...);   // 0x00000001400649E0
// iblis: differs the definition takes untyped parameters; this caller passes a buffer and its size
void sub_0000000140BC7350(const char* szName);   // 0x0000000140BC7350
void sub_00000001408231D0(void* pOwner, int nIndex);   // 0x00000001408231D0

struct NetThread_140822CB0
{
    void* pOwner;        // 0x00
    char _unk0x08[0x18];
    int nIndex;          // 0x20
};

// Thread entry: names the thread "NetThread <n>" and runs its loop.
// 0x0000000140822CB0
unsigned int sub_0000000140822CB0(NetThread_140822CB0* pThread)
{
    char szName[0x20];
    sub_00000001400649E0(szName, sizeof(szName), "NetThread %d", pThread->nIndex);
    sub_0000000140BC7350(szName);
    sub_00000001408231D0(pThread->pOwner, pThread->nIndex);
    return 0;
}
