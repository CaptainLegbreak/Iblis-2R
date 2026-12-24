int sub_000000014005FAE0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, ...);   // 0x000000014005FAE0
// iblis: differs the definition takes untyped parameters; this caller passes a buffer and its size
void sub_0000000140B4CEE0(const char* szName);   // 0x0000000140B4CEE0
void sub_00000001407B20B0(void* pOwner, int nIndex);   // 0x00000001407B20B0

struct NetThread_1407B1B90
{
    void* pOwner;        // 0x00
    char _unk0x08[0x18];
    int nIndex;          // 0x20
};

// Thread entry: names the thread "NetThread <n>" and runs its loop.
// 0x00000001407B1B90
unsigned int sub_00000001407B1B90(NetThread_1407B1B90* pThread)
{
    char szName[0x20];
    sub_000000014005FAE0(szName, sizeof(szName), "NetThread %d", pThread->nIndex);
    sub_0000000140B4CEE0(szName);
    sub_00000001407B20B0(pThread->pOwner, pThread->nIndex);
    return 0;
}
