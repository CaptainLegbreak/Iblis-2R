// A two-pointer handle that is moved into a by-value parameter (its move constructor empties the source).
struct Handle_1412FD5E0
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08

    Handle_1412FD5E0(Handle_1412FD5E0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
    ~Handle_1412FD5E0();
};

struct Inner_1412FD5E0
{
    void sub_00000001412FC930(void* pArg1, Handle_1412FD5E0 tHandle);   // 0x00000001412FC930
};

struct Owner_1412FD5E0
{
    void* pHeader;              // 0x00
    Inner_1412FD5E0 tInner;     // 0x08

    void sub_00000001412FD5E0(void* pArg1, Handle_1412FD5E0&& tHandle);
};

// 0x00000001412FD5E0
void Owner_1412FD5E0::sub_00000001412FD5E0(void* pArg1, Handle_1412FD5E0&& tHandle)
{
    tInner.sub_00000001412FC930(pArg1, static_cast<Handle_1412FD5E0&&>(tHandle));
}
