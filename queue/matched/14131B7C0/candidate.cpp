// 0x000000014131B7C0  calls a stored callable's second slot with a true flag

struct sub_000000014131B7C0_Tag
{
    bool bValue;    // 0x00
    int nUnused;    // 0x04
};

struct sub_000000014131B7C0_Impl
{
    virtual void Slot0();
    virtual void Invoke(sub_000000014131B7C0_Tag* pTag);
};

struct sub_000000014131B7C0_Function
{
    unsigned long long nTaggedPointer;     // bit 0: the implementation is on the heap

    sub_000000014131B7C0_Impl* GetObject()
    {
        if (*reinterpret_cast<const unsigned char*>(this) & 1)
            return reinterpret_cast<sub_000000014131B7C0_Impl*>(nTaggedPointer & ~1ull);
        return reinterpret_cast<sub_000000014131B7C0_Impl*>(this);
    }
};

// 0x000000014131B7C0
void sub_000000014131B7C0(sub_000000014131B7C0_Tag tTag, sub_000000014131B7C0_Function* pFunction)
{
    tTag.bValue = true;
    pFunction->GetObject()->Invoke(&tTag);
}
