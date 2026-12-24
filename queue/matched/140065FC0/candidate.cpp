// Destroys a range of generated messages with two owned sub-messages; the default instance owns none.
struct Owned_0000000140065FC0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_0000000140065FC0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned long long nCached;         // 0x10
    Owned_0000000140065FC0* pFirst;     // 0x18
    Owned_0000000140065FC0* pSecond;    // 0x20
    unsigned long long nBits;           // 0x28
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message_0000000140065FC0* SettingsUpdated_default_instance_;   // 0x0000000141CEDB30
extern const char g_000000014165D558[];   // 0x000000014165D558
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x0000000140065FC0
void sub_0000000140065FC0(Message_0000000140065FC0* pBegin, Message_0000000140065FC0* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin == SettingsUpdated_default_instance_)
            pBegin->pVtbl = g_000000014165D558;
        else
        {
            pBegin->pVtbl = g_000000014165D558;
            if (pBegin->pFirst)
                pBegin->pFirst->Destroy(1);
            if (pBegin->pSecond)
                pBegin->pSecond->Destroy(1);
        }
        sub_0000000140A02FE0(&pBegin->pMetadata);
        pBegin->pVtbl = g_000000014167F0C8;
    }
}
