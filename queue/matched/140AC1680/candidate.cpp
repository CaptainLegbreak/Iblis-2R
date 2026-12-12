struct sub_0000000140AC1680_String
{
    void* pVtbl;
    union
    {
        struct
        {
            short nLengthAndFlags;              // 0x08
            unsigned short aBuffer[27];         // 0x0A
        } tStack;
        struct
        {
            short nLengthAndFlags;              // 0x08
            int nLength;                        // 0x0C
            int nCapacity;                      // 0x10
            unsigned short* pArray;             // 0x18
        } tHeap;
    };

    int GetLength() const
    {
        return tHeap.nLengthAndFlags >= 0 ? tHeap.nLengthAndFlags >> 5 : tHeap.nLength;
    }

    const unsigned short* GetArray() const
    {
        return (tHeap.nLengthAndFlags & 2) ? tStack.aBuffer : tHeap.pArray;
    }
};

// 0x0000000140AC1680
unsigned short sub_0000000140AC1680(int nOffset, const sub_0000000140AC1680_String* pThis)
{
    if (static_cast<unsigned int>(nOffset) < static_cast<unsigned int>(pThis->GetLength()))
    {
        return pThis->GetArray()[nOffset];
    }
    return 0xFFFF;
}
