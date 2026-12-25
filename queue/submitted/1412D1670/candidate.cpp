struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                       // 0x18

    ~String_14007A040()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_14007A040& operator=(String_14007A040&& t) { MoveFrom(t); return *this; }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
String_14007A040 sub_00000001412D0E60();   // 0x00000001412D0E60

inline String_14007A040& Temp(String_14007A040&& t) { return t; }
struct Object_1412D1670
{
    char pad000[0x48];
    String_14007A040 tText;                 // 0x48
};

// The object's text, made the first time it is asked for.
// 0x00000001412D1670
const String_14007A040& sub_00000001412D1670(Object_1412D1670* pThis)
{
    if (!pThis->tText.nSize)
        pThis->tText = sub_00000001412D0E60();
    return pThis->tText;
}
