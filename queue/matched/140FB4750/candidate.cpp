struct sub_0000000140FB4750_Tag
{
    void* pReserved;
    const char* pszText;
    int nLength;
};

class sub_0000000140FB4750_Sampler
{
public:
    sub_0000000140FB4750_Tag GetTags();
};

// 0x0000000140FB4750
sub_0000000140FB4750_Tag sub_0000000140FB4750_Sampler::GetTags()
{
    sub_0000000140FB4750_Tag tag;
    tag.pReserved = 0;
    tag.pszText = "sampler data text";
    tag.nLength = 17;
    return tag;
}
