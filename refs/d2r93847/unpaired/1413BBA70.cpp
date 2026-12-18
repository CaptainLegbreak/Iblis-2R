// Constructor: copies an int from the first source and the int at +0x00 and the range at +0x08/+0x10 from the
// second. Written from the disassembly as a plain function.

struct sub_00000001413BBA70_Range
{
    void* pValue;                                    // +0x00

    sub_00000001413BBA70_Range* Assign(void* pFirst, void* pSecond);   // 0x0000000140076190
};

struct sub_00000001413BBA70_Source
{
    int nValue;                                      // +0x00
    char _unk0x04[0x4];
    void* pFirst;                                    // +0x08
    void* pSecond;                                   // +0x10
};

struct sub_00000001413BBA70_Object
{
    int nId;                                         // +0x00
    char _unk0x04[0x4];
    int nValue;                                      // +0x08
    char _unk0x0C[0x4];
    sub_00000001413BBA70_Range tRange;               // +0x10

    sub_00000001413BBA70_Object(const int& nId, const sub_00000001413BBA70_Source& tSource);
};

// 0x00000001413BBA70
sub_00000001413BBA70_Object::sub_00000001413BBA70_Object(const int& nIdIn, const sub_00000001413BBA70_Source& tSource)
    : nId(nIdIn), nValue(tSource.nValue)
{
    tRange.Assign(tSource.pFirst, tSource.pSecond);
}
