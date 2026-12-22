// Runs 0x140C1C030 on the request, then invokes the completion callback with an empty result and an empty error
// (an error object with an empty message), and destroys the error.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern const char g_0000000141805068[];   // 0x0000000141805068
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140C1BF70
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_140C1BF70() { pData = aBuffer; nCapacity = (long long)0x800000000000000Full; nSize = 0; aBuffer[0] = 0; }
    ~String_140C1BF70()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Base_1413BC630
{
    const void* pVtbl;
    ~Base_1413BC630() { pVtbl = g_000000014176C5F0; }
};
struct Error_140C1BF70 : Base_1413BC630
{
    String_140C1BF70 tMessage;              // 0x08
    void* pDetail;                          // 0x30

    Error_140C1BF70() : pDetail(nullptr) { pVtbl = g_0000000141805068; }
    ~Error_140C1BF70() { pVtbl = g_0000000141805068; }
};

struct Handler_140C1BF70
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void** ppResult, Error_140C1BF70* pError);    // 0x08
};
struct Function_140C1BF70
{
    unsigned long long nTag;                // 0x00
    unsigned long long aStorage[4];         // 0x08

    Handler_140C1BF70* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_140C1BF70*)(nTag & ~1ull) : (Handler_140C1BF70*)this;
    }
};
void sub_0000000140C1C030(void* pFirst, void* pSecond);   // 0x0000000140C1C030

// 0x0000000140C1BF70
void sub_0000000140C1BF70(void* pFirst, void* pSecond, Function_140C1BF70* pCallback)
{
    sub_0000000140C1C030(pFirst, pSecond);
    void* pResult = nullptr;
    Error_140C1BF70 tError;
    pCallback->Get()->Invoke(&pResult, &tError);
}
