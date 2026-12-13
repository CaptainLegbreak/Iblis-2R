struct sub_0000000140F9C320_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140F9C320_Sampler
{
public:
    sub_0000000140F9C320_Tag GetTags();
};

// 0x0000000140F9C320
sub_0000000140F9C320_Tag sub_0000000140F9C320_Sampler::GetTags()
{
    sub_0000000140F9C320_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data audio sound spectrum waveform";
    tag.nLength = 42;
    return tag;
}
