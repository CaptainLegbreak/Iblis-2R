struct D2TypeNameStrc
{
    void* pUnknown;                         // 0x00
    const char* szName;                     // 0x08
    int nLength;                            // 0x10
};

struct D2AnimTrackSamplerDataStrc
{
    D2TypeNameStrc GetTypeName() const;
};

// Returns the sampler data type's name and its length.
// 0x0000000140F84560
D2TypeNameStrc D2AnimTrackSamplerDataStrc::GetTypeName() const
{
    D2TypeNameStrc tName;
    tName.pUnknown = nullptr;
    tName.szName = "sampler data anim track animtrack";
    tName.nLength = 0x21;
    return tName;
}
