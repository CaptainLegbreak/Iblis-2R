// Destructor of a generated message with two owned sub-messages and a repeated field; the default instance owns
// none.
struct Owned_14121EDE0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Message_14121EDE0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned long long nCached;             // 0x10
    Owned_14121EDE0* pFirst;                // 0x18
    char aRepeated[0x18];                   // 0x20
    Owned_14121EDE0* pSecond;               // 0x38
};

void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
extern Message_14121EDE0* g_0000000141E0FF58;   // 0x0000000141E0FF58
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417E0658[];   // 0x00000001417E0658
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x000000014121EDE0
void sub_000000014121EDE0(Message_14121EDE0* pThis)
{
    if (pThis == g_0000000141E0FF58)
        pThis->pVtbl = g_00000001417E0658;
    else
    {
        pThis->pVtbl = g_00000001417E0658;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_0000000140724520((Array_140724520*)pThis->aRepeated);
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
