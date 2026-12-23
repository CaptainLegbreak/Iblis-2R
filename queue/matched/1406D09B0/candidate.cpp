class D2GlobalStateStrc {
public:
    virtual void v0();
    virtual void* alloc(__int64 n, int align);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// 0x00000001406D09B0
void* sub_00000001406D09B0(void* unused, int n)
{
    return ((D2GlobalStateStrc*)((char*)&g_0000000141A87F18))->alloc(n, 16);
}
