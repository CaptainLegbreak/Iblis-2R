// A two-pointer handle that is moved into a by-value parameter (its move constructor empties the source).
struct Handle_1412B4230
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08

    Handle_1412B4230(Handle_1412B4230&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
    ~Handle_1412B4230();
};

struct Inner_1412B4230
{
    void sub_00000001412B30F0(void* pArg1, void* pArg2, Handle_1412B4230 tHandle);   // 0x00000001412B30F0
};

struct Owner_1412B4230
{
    void* pHeader;              // 0x00
    Inner_1412B4230 tInner;     // 0x08

    void sub_00000001412B4230(void* pArg1, void* pArg2, Handle_1412B4230&& tHandle);
};

// 0x00000001412B4230
void Owner_1412B4230::sub_00000001412B4230(void* pArg1, void* pArg2, Handle_1412B4230&& tHandle)
{
    tInner.sub_00000001412B30F0(pArg1, pArg2, static_cast<Handle_1412B4230&&>(tHandle));
}
