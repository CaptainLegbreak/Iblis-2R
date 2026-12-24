class D2GlobalStateStrc {
public:
    virtual void v0();
    virtual void* alloc(__int64 n, int align);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// 0x0000000140660E10
void* sub_0000000140660E10(void* unused, int n)
{
    return ((D2GlobalStateStrc*)((char*)&g_0000000141998D18))->alloc(n, 16);
}
