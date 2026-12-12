// Invokes the bound callback with its context, the stored request block and size, and the caller's id and data.

struct Context;
struct Request;
struct Binding;
typedef void (*Callback)(Context* pContext, Request* pRequest, unsigned int nSize, unsigned int nId, void* pData);

struct Binding
{
    void* pVtbl;
    Callback pfnCallback;
    unsigned char pad10[4];
    unsigned int nSize;
    unsigned char aRequest[0x48 - 0x18];
    Context* pContext;
};

// 0x00000001410FAAF0
void sub_00000001410FAAF0(Binding* pBinding, unsigned int* pId, void* pData)
{
    pBinding->pfnCallback(pBinding->pContext, reinterpret_cast<Request*>(pBinding->aRequest), pBinding->nSize, *pId, pData);
}
