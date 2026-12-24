// Closes the two handles held by the object, then shuts down both halves of its linked session.

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

void sub_0000000140B0B820(void* pChannel);   // 0x0000000140B0B820

struct Connection_140B0E090
{
    char pad000[0x1A0];
    void* pReadHandle;             // +0x1A0
    char pad1A8[0x10];
    void* pWriteHandle;            // +0x1B8
    char* pSession;                // +0x1C0
};

// 0x0000000140B0E090
void sub_0000000140B0E090(Connection_140B0E090* pConnection)
{
    gpfn_00000001418A86E8(pConnection->pWriteHandle);
    pConnection->pWriteHandle = 0;
    gpfn_00000001418A86E8(pConnection->pReadHandle);
    pConnection->pReadHandle = 0;
    if (pConnection->pSession)
    {
        sub_0000000140B0B820(pConnection->pSession + 8);
        sub_0000000140B0B820(pConnection->pSession + 0x240);
    }
}
