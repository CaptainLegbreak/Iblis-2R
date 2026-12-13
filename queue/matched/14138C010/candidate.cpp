// A two-pointer handle that is moved into a by-value parameter (its move constructor empties the source).
struct Handle_14138C010
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08

    Handle_14138C010(Handle_14138C010&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
    ~Handle_14138C010();
};

struct Inner_14138C010
{
    void sub_000000014138B360(void* pArg1, Handle_14138C010 tHandle);   // 0x000000014138B360
};

struct Owner_14138C010
{
    void* pHeader;              // 0x00
    Inner_14138C010 tInner;     // 0x08

    void sub_000000014138C010(void* pArg1, Handle_14138C010&& tHandle);
};

// 0x000000014138C010
void Owner_14138C010::sub_000000014138C010(void* pArg1, Handle_14138C010&& tHandle)
{
    tInner.sub_000000014138B360(pArg1, static_cast<Handle_14138C010&&>(tHandle));
}
