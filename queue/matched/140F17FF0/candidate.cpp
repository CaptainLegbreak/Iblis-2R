struct sub_0000000140F17FF0_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140F17FF0_Sampler
{
public:
    sub_0000000140F17FF0_Tag GetTags();
};

// 0x0000000140F17FF0
sub_0000000140F17FF0_Tag sub_0000000140F17FF0_Sampler::GetTags()
{
    sub_0000000140F17FF0_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data audio sound spectrum waveform";
    tag.nLength = 42;
    return tag;
}
