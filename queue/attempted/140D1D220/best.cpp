struct IStored_140D1D220
{
    virtual void* Destroy(unsigned int nFlags);
};

// Inline storage, or a heap pointer tagged with bit 0.
struct Storage_140D1D220
{
    union
    {
        unsigned char nFlags;           // 0x00 (bit 0: on the heap)
        unsigned long long nTagged;     // 0x00
    };
};

void sub_000000014005F1C0(Storage_140D1D220* pStorage);   // 0x000000014005F1C0

inline IStored_140D1D220* GetStored(Storage_140D1D220* pStorage)
{
    if (pStorage->nFlags & 1)
        return reinterpret_cast<IStored_140D1D220*>(pStorage->nTagged & ~1ull);
    return reinterpret_cast<IStored_140D1D220*>(pStorage);
}

// 0x0000000140D1D220
void sub_0000000140D1D220(void* pThis, Storage_140D1D220* pStorage)
{
    if (IStored_140D1D220* pStored = GetStored(pStorage))
    {
        pStored->Destroy(0);
        sub_000000014005F1C0(pStorage);
    }
}
