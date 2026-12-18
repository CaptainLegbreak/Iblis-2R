void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

struct sub_000000014121B9A0_Object
{
    ~sub_000000014121B9A0_Object();   // 0x000000014121CE20

    char _unk0x00[0x108E0];
};

// 0x000000014121B9A0
void sub_000000014121B9A0(sub_000000014121B9A0_Object* pObject)
{
    delete pObject;
}
