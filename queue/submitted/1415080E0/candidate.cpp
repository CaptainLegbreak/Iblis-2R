class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_1415080E0
{
    char _unk00[0xF0];
    char tStream[8];                // 0xF0
};

// Write callback: copies size * count bytes into the writer's stream and reports them all written.
// 0x00000001415080E0
unsigned long long sub_00000001415080E0(const char* pData, unsigned long long nSize, unsigned long long nCount, Writer_1415080E0* pWriter)
{
    nSize *= nCount;
    String_140035890 tText;
    sub_000000014005CDA0(&tText, pData, nSize);
    sub_0000000140326C60(reinterpret_cast<sub_0000000140326C60_Stream*>(pWriter->tStream), tText.pData, tText.nSize);
    return nSize;
}
