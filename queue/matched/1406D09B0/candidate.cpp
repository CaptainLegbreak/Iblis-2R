class D2GlobalStateStrc {
public:
    virtual void v0();
    virtual void* alloc(__int64 n, int align);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

// 0x00000001406D09B0
void* sub_00000001406D09B0(void* unused, int n)
{
    return ((D2GlobalStateStrc*)g_0000000141A87F18)->alloc(n, 16);
}
