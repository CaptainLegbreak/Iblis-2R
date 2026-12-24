struct sub_0000000140F30420_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140F30420_Sampler
{
public:
    sub_0000000140F30420_Tag GetTags();
};

// 0x0000000140F30420
sub_0000000140F30420_Tag sub_0000000140F30420_Sampler::GetTags()
{
    sub_0000000140F30420_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data text";
    tag.nLength = 17;
    return tag;
}
