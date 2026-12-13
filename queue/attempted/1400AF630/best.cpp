void sub_0000000140064FB0(void* pThis);   // 0x0000000140064FB0
void sub_00000001400892B0(int nHandle);   // 0x00000001400892B0

struct Handle_1400AF630
{
    int nHandle;

    Handle_1400AF630() : nHandle(0) {}
    Handle_1400AF630(Handle_1400AF630&& other) : nHandle(other.nHandle) { other.nHandle = 0; }
    ~Handle_1400AF630() { sub_00000001400892B0(nHandle); }
};

struct Entry_1400AF630
{
    char unk0x00[0x28];
    Handle_1400AF630 tHandle;               // 0x28
};

Entry_1400AF630* sub_00000001400893F0(int nHandle);   // 0x00000001400893F0

struct Registry_1400AF630
{
    Handle_1400AF630 Take(Handle_1400AF630&& tKey);
};

// 0x00000001400AF630
Handle_1400AF630 Registry_1400AF630::Take(Handle_1400AF630&& tKey)
{
    Handle_1400AF630 tLocal(static_cast<Handle_1400AF630&&>(tKey));
    sub_0000000140064FB0(this);
    Entry_1400AF630* pEntry = sub_00000001400893F0(tLocal.nHandle);
    if (!pEntry)
        return Handle_1400AF630();
    Handle_1400AF630 tMoved(static_cast<Handle_1400AF630&&>(pEntry->tHandle));
    return static_cast<Handle_1400AF630&&>(tMoved);
}
