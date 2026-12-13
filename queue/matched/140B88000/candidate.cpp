// Closes the two handles held by the object, then shuts down both halves of its linked session.

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

void sub_0000000140B85790(void* pChannel);   // 0x0000000140B85790

struct Connection_140B88000
{
    char pad000[0x1A0];
    void* pReadHandle;             // +0x1A0
    char pad1A8[0x10];
    void* pWriteHandle;            // +0x1B8
    char* pSession;                // +0x1C0
};

// 0x0000000140B88000
void sub_0000000140B88000(Connection_140B88000* pConnection)
{
    gpfn_0000000141997548(pConnection->pWriteHandle);
    pConnection->pWriteHandle = 0;
    gpfn_0000000141997548(pConnection->pReadHandle);
    pConnection->pReadHandle = 0;
    if (pConnection->pSession)
    {
        sub_0000000140B85790(pConnection->pSession + 8);
        sub_0000000140B85790(pConnection->pSession + 0x240);
    }
}
