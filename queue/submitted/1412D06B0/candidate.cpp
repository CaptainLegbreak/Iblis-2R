struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1412D06B0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                       // 0x18

    String_1412D06B0(const char* pText, unsigned long long nTextLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nTextLength);
    }
    ~String_1412D06B0()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Sink_1412D06B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Write(const char* pText, unsigned long long nLength, int nFlag);
};
struct Object_1412D06B0
{
    char pad000[0x180];
    Sink_1412D06B0* pSink;                       // 0x180
};

// Passes a copy of the text on to the object's sink, when it has one.
// 0x00000001412D06B0
void sub_00000001412D06B0(Object_1412D06B0* pThis, const char* pText, unsigned long long nLength)
{
    if (pThis->pSink)
    {
        String_1412D06B0 tText(pText, nLength);
        pThis->pSink->Write(tText.pData, tText.nLength, 1);
    }
}
