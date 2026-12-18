// The characters of a shared string: null without one; otherwise 0x140A36D90 first, then the inline buffer (+0x20)
// or, when the capacity at +0x10 is negative, the heap pointer stored there. Written from the disassembly.

struct sub_0000000140A35E00_Data
{
    char _unk0x00[0x10];
    int nCapacity;                                   // +0x10
    char _unk0x14[0xC];
    char aBuffer[8];                                 // +0x20

    const char* GetText() const
    {
        return nCapacity < 0 ? *reinterpret_cast<char* const*>(aBuffer) : aBuffer;
    }
};

struct sub_0000000140A35E00_String
{
    sub_0000000140A35E00_Data* pData;                // +0x00
};

void sub_0000000140A36D90(sub_0000000140A35E00_String* pString);   // 0x0000000140A36D90

// 0x0000000140A35E00
const char* sub_0000000140A35E00(sub_0000000140A35E00_String* pString)
{
    if (!pString->pData)
    {
        return nullptr;
    }

    sub_0000000140A36D90(pString);
    return pString->pData->GetText();
}
