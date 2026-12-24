struct sub_0000000140F27470_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140F27470_Sampler
{
public:
    sub_0000000140F27470_Tag GetTags();
};

// 0x0000000140F27470
sub_0000000140F27470_Tag sub_0000000140F27470_Sampler::GetTags()
{
    sub_0000000140F27470_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data turbulence vectorfield";
    tag.nLength = 35;
    return tag;
}
