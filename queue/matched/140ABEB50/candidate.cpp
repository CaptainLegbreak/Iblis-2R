struct sub_0000000140ABEB50_Pair { void* pFirst; void* pSecond; };
struct sub_0000000140ABEB50_Result
{
    void* aData[4];
    sub_0000000140ABEB50_Result(void* pFirst, void* pSecond);   // 0x000000014005CDA0
};
class sub_0000000140ABEB50_Owner
{
public:
    sub_0000000140ABEB50_Result Make(void* pUnused, sub_0000000140ABEB50_Pair pair);
};

// 0x0000000140ABEB50
sub_0000000140ABEB50_Result sub_0000000140ABEB50_Owner::Make(void* pUnused, sub_0000000140ABEB50_Pair pair)
{
    return sub_0000000140ABEB50_Result(pair.pFirst, pair.pSecond);
}
