struct sub_00000001415AD330_Impl
{
    virtual void Destroy(int nFlags);
};

struct sub_00000001415AD330_Holder
{
    unsigned long long nTagged;
};

void sub_000000014005F1C0(sub_00000001415AD330_Holder* pHolder);   // 0x000000014005F1C0
extern sub_00000001415AD330_Holder g_00000001419D40A0;   // 0x00000001419D40A0

// 0x00000001415AD330
void sub_00000001415AD330()
{
    sub_00000001415AD330_Impl* pImpl;
    if (g_00000001419D40A0.nTagged & 1)
    {
        pImpl = reinterpret_cast<sub_00000001415AD330_Impl*>(g_00000001419D40A0.nTagged & ~1ull);
        if (pImpl != nullptr)
        {
            goto destroy;
        }
        return;
    }
    pImpl = reinterpret_cast<sub_00000001415AD330_Impl*>(&g_00000001419D40A0);
destroy:
    pImpl->Destroy(0);
    sub_000000014005F1C0(&g_00000001419D40A0);
}
