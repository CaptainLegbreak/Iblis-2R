struct sub_0000000140FB9D90_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140FB9D90_Sampler
{
public:
    sub_0000000140FB9D90_Tag GetTags();
};

// 0x0000000140FB9D90
sub_0000000140FB9D90_Tag sub_0000000140FB9D90_Sampler::GetTags()
{
    sub_0000000140FB9D90_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data event stream";
    tag.nLength = 25;
    return tag;
}
