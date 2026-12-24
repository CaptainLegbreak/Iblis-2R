struct IUnknownIface
{
    virtual void V00(int nArg);
};

extern IUnknownIface* g_0000000141E36918;   // 0x0000000141E36918

// 0x00000001409EFE90
void sub_00000001409EFE90()
{
    if (g_0000000141E36918)
        g_0000000141E36918->V00(1);
}
