// 0x00000001407E3410  returns the shader sampler name for a sampler parameter type (14 to 22), or an empty view.

struct StringView_1407E3410
{
    const char* pData;      // 0x00
    int nLength;            // 0x08
};

// 0x00000001407E3410
StringView_1407E3410 sub_00000001407E3410(int nType)
{
    StringView_1407E3410 tName;
    switch (nType)
    {
    case 14: tName.pData = "samplerCurve1"; tName.nLength = 13; return tName;
    case 15: tName.pData = "samplerShape"; tName.nLength = 12; return tName;
    case 16: tName.pData = "samplerTexture3"; tName.nLength = 15; return tName;
    case 18: tName.pData = "samplerAudio"; tName.nLength = 12; return tName;
    case 19: tName.pData = "samplerVectorField"; tName.nLength = 18; return tName;
    case 20: tName.pData = "samplerText"; tName.nLength = 11; return tName;
    case 21: tName.pData = "samplerAnimPath"; tName.nLength = 15; return tName;
    case 22: tName.pData = "samplerEventStream"; tName.nLength = 18; return tName;
    }
    tName.pData = nullptr;
    tName.nLength = 0;
    return tName;
}
