struct Server_1412C1F30
{
    void Bind();   // 0x00000001412C1F30
};

struct Callable_1412C4570
{
    const void* pVtbl;                      // 0x00
    Server_1412C1F30* pServer;              // 0x08
};

// Calls the bound server.
// 0x00000001412C4570
void sub_00000001412C4570(Callable_1412C4570* pThis)
{
    pThis->pServer->Bind();
}
