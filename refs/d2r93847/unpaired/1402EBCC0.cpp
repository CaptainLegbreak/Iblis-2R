void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

struct sub_00000001402EBCC0_Object
{
    ~sub_00000001402EBCC0_Object();   // 0x00000001402EA850

    char _unk0x00[0x30];
};

// The owning pointer's deleter.
// 0x00000001402EBCC0
void sub_00000001402EBCC0(void* pUnused, sub_00000001402EBCC0_Object* pObject)
{
    delete pObject;
}
