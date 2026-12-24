struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// A small string: heap storage unless the top bit of the capacity marks the inline buffer.
struct String_00000001412CE840
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18
    String_00000001412CE840(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_00000001412CE840()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void sub_00000001412CE8C0(void* pThis, const String_00000001412CE840& tMessage);   // 0x00000001412CE8C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Reports a TLS certificate failure through 0x1412CE8C0 and returns false.
// 0x00000001412CE840
bool sub_00000001412CE840(void* pThis)
{
    String_00000001412CE840 tMessage("Tls Cert Fail", 13);
    sub_00000001412CE8C0(pThis, tMessage);
    return false;
}
