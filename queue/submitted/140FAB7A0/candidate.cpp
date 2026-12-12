struct sub_0000000140FAB7A0_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140FAB7A0_Sampler
{
public:
    sub_0000000140FAB7A0_Tag GetTags();
};

// 0x0000000140FAB7A0
sub_0000000140FAB7A0_Tag sub_0000000140FAB7A0_Sampler::GetTags()
{
    sub_0000000140FAB7A0_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data turbulence vectorfield";
    tag.nLength = 35;
    return tag;
}
