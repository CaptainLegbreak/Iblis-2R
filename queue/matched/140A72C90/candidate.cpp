typedef void (*FreeFn140A76ED0)(void* pContext, void* pMemory);
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the runtime free takes the block; the void() declarations leave its argument out
void sub_0000000140A5BC60(void* pMember);   // 0x0000000140A5BC60
void sub_00000001413A62F0(void* pObject);   // 0x00000001413A62F0

struct Object_140A72C90
{
    void* pOwned;          // 0x00
    char _unk0x08[0x50];
    char aMember[0x8];     // 0x58
};

// 0x0000000140A72C90
Object_140A72C90* sub_0000000140A72C90(Object_140A72C90* pThis)
{
    sub_0000000140A5BC60(pThis->aMember);
    if (pThis->pOwned)
        sub_00000001413A62F0(pThis->pOwned);
    if (pThis != (Object_140A72C90*)"")
    {
        if (g_0000000141E791E8)
            g_0000000141E791E8(g_0000000141E791E0, pThis);
        else
            sub_00000001414E8158(pThis);
    }
    return pThis;
}
