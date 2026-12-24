struct sub_0000000140F1EF30_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140F1EF30_Sampler
{
public:
    sub_0000000140F1EF30_Tag GetTags();
};

// 0x0000000140F1EF30
sub_0000000140F1EF30_Tag sub_0000000140F1EF30_Sampler::GetTags()
{
    sub_0000000140F1EF30_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data shape geometry box sphere complex_ellipsoid cylinder capsule cone mesh";
    tag.nLength = 83;
    return tag;
}
