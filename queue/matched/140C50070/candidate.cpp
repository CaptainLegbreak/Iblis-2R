// 0x0000000140C50070  destroys every 0x38-byte message in the array in place and empties it

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Field_140C50070
{
    void* unk0x00[6];                       // 0x00
};

void sub_0000000140A7CCF0(void* pField);   // 0x0000000140A7CCF0

struct Message_140C50070
{
    void** volatile pVtbl;                  // 0x00  volatile stands in for the compiler-written vptr store
    Field_140C50070 tField;                 // 0x08
};

struct Array_140C50070
{
    Message_140C50070* pData;               // 0x00
    unsigned __int64 nCount;                // 0x08
};

// 0x0000000140C50070
void sub_0000000140C50070(Array_140C50070* pArray)
{
    Message_140C50070* pEnd = pArray->pData + pArray->nCount;
    for (Message_140C50070* pMessage = pArray->pData; pMessage != pEnd; ++pMessage)
    {
        pMessage->pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&pMessage->tField);
        pMessage->pVtbl = (void**)((char*)g_000000014176C5F0);
    }
    pArray->nCount = 0;
}
