void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

struct sub_0000000140F6D4D0_Object
{
    ~sub_0000000140F6D4D0_Object();   // 0x0000000140F69890

    char _unk0x00[0xE0];
};

// The owning pointer's deleter.
// 0x0000000140F6D4D0
void sub_0000000140F6D4D0(void* pUnused, sub_0000000140F6D4D0_Object* pObject)
{
    delete pObject;
}
