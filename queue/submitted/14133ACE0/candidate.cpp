// A two-pointer handle that is moved into a by-value parameter (its move constructor empties the source).
struct Handle_14133ACE0
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08

    Handle_14133ACE0(Handle_14133ACE0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
    ~Handle_14133ACE0();
};

struct Inner_14133ACE0
{
    void sub_0000000141339BA0(void* pArg1, void* pArg2, Handle_14133ACE0 tHandle);   // 0x0000000141339BA0
};

struct Owner_14133ACE0
{
    void* pHeader;              // 0x00
    Inner_14133ACE0 tInner;     // 0x08

    void sub_000000014133ACE0(void* pArg1, void* pArg2, Handle_14133ACE0&& tHandle);
};

// 0x000000014133ACE0
void Owner_14133ACE0::sub_000000014133ACE0(void* pArg1, void* pArg2, Handle_14133ACE0&& tHandle)
{
    tInner.sub_0000000141339BA0(pArg1, pArg2, static_cast<Handle_14133ACE0&&>(tHandle));
}
