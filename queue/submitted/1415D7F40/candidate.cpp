struct sub_00000001415D7F40_Impl
{
    virtual void Destroy(int nFlags);
};

struct sub_00000001415D7F40_Holder
{
    unsigned long long nTagged;
};

void sub_000000014005F1C0(sub_00000001415D7F40_Holder* pHolder);   // 0x000000014005F1C0
extern sub_00000001415D7F40_Holder g_0000000141D23C98;   // 0x0000000141D23C98

// 0x00000001415D7F40
void sub_00000001415D7F40()
{
    sub_00000001415D7F40_Impl* pImpl;
    if (g_0000000141D23C98.nTagged & 1)
    {
        pImpl = reinterpret_cast<sub_00000001415D7F40_Impl*>(g_0000000141D23C98.nTagged & ~1ull);
        if (pImpl != nullptr)
        {
            goto destroy;
        }
        return;
    }
    pImpl = reinterpret_cast<sub_00000001415D7F40_Impl*>(&g_0000000141D23C98);
destroy:
    pImpl->Destroy(0);
    sub_000000014005F1C0(&g_0000000141D23C98);
}
