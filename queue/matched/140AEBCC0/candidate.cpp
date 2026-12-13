typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the object

class IOwned_140AEBCC0
{
public:
    virtual void Destroy(unsigned int nFlags);
};

struct Member_140AEBCC0
{
    unsigned char aData[0x40];              // 0x00
};

void sub_0000000140AC19E0(Member_140AEBCC0* pMember);   // 0x0000000140AC19E0

struct Object_140AEBCC0
{
    void* pVtbl;                            // 0x00
    Member_140AEBCC0 tMember;               // 0x08
    IOwned_140AEBCC0* pOwned;               // 0x48
};

// 0x0000000140AEBCC0
Object_140AEBCC0* sub_0000000140AEBCC0(Object_140AEBCC0* pThis)
{
    if (pThis->pOwned)
    {
        pThis->pOwned->Destroy(1);
    }
    sub_0000000140AC19E0(&pThis->tMember);
    if ((const void*)pThis != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pThis);
        else
            sub_000000014157AA04(pThis);
    }
    return pThis;
}
