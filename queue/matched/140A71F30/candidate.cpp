typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the object

class IOwned_140A71F30
{
public:
    virtual void Destroy(unsigned int nFlags);
};

struct Member_140A71F30
{
    unsigned char aData[0x40];              // 0x00
};

void sub_0000000140A47C50(Member_140A71F30* pMember);   // 0x0000000140A47C50

struct Object_140A71F30
{
    void* pVtbl;                            // 0x00
    Member_140A71F30 tMember;               // 0x08
    IOwned_140A71F30* pOwned;               // 0x48
};

// 0x0000000140A71F30
Object_140A71F30* sub_0000000140A71F30(Object_140A71F30* pThis)
{
    if (pThis->pOwned)
    {
        pThis->pOwned->Destroy(1);
    }
    sub_0000000140A47C50(&pThis->tMember);
    if ((const void*)pThis != "")
    {
        if (g_0000000141E791E8)
            g_0000000141E791E8(g_0000000141E791E0, pThis);
        else
            sub_00000001414E8158(pThis);
    }
    return pThis;
}
