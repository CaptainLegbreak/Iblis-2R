struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);
};

// Move assignment: a string in its own buffer is copied; otherwise its heap buffer is taken over (after freeing this
// one's) and the source is left empty in its own buffer.
// 0x000000014007A040
void String_14007A040::MoveFrom(String_14007A040& tOther)
{
    if (!tOther.bLocal)
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = tOther.pData;
        bLocal = 0;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = tOther.aBuffer;
        tOther.nSize = 0;
        tOther.nCapacity = 15;
        tOther.bLocal = 1;
        tOther.pData[0] = 0;
    }
    else
        ((String_1400357E0*)this)->assign(tOther.pData, tOther.nSize);
}
