// Destroys a range of generated messages with two owned sub-messages; the default instance owns none.
struct Owned_000000014006B7E0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_000000014071D140
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned long long nCached;         // 0x10
    Owned_000000014006B7E0* pFirst;     // 0x18
    Owned_000000014006B7E0* pSecond;    // 0x20
    unsigned long long nBits;           // 0x28
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Deletable_000000014071D140* SettingsUpdated_default_instance_;   // 0x0000000141DDCD40
// iblis: differs the default instance of this message; only compared by address here
extern const char g_000000014174A140[];   // 0x000000014174A140
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x000000014006B7E0
void sub_000000014006B7E0(Deletable_000000014071D140* pBegin, Deletable_000000014071D140* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin == SettingsUpdated_default_instance_)
            pBegin->pVtbl = g_000000014174A140;
        else
        {
            pBegin->pVtbl = g_000000014174A140;
            if (pBegin->pFirst)
                pBegin->pFirst->Destroy(1);
            if (pBegin->pSecond)
                pBegin->pSecond->Destroy(1);
        }
        sub_0000000140A7CCF0(&pBegin->pMetadata);
        pBegin->pVtbl = g_000000014176C5F0;
    }
}
