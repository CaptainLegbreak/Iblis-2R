typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block

inline void FreeBlock_0000000140A76E30(void* pBlock)
{
    if (pBlock == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pBlock);
    else
        sub_00000001414E8158(pBlock);
}

class Child_0000000140A76E30
{
public:
    virtual void Delete(int nFlags);
};

struct Object_0000000140A76E30
{
    char unk0x00[0x08];
    Child_0000000140A76E30* pChild;   // 0x08
};

// 0x0000000140A76E30
void sub_0000000140A76E30(Object_0000000140A76E30* pThis)
{
    if (pThis->pChild)
        pThis->pChild->Delete(1);
    FreeBlock_0000000140A76E30(pThis);
}
