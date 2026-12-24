struct sub_0000000140F35AC0_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140F35AC0_Sampler
{
public:
    sub_0000000140F35AC0_Tag GetTags();
};

// 0x0000000140F35AC0
sub_0000000140F35AC0_Tag sub_0000000140F35AC0_Sampler::GetTags()
{
    sub_0000000140F35AC0_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data event stream";
    tag.nLength = 25;
    return tag;
}
