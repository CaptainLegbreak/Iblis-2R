struct sub_0000000140A44DC0_Pair { void* pFirst; void* pSecond; };
struct sub_0000000140A44DC0_Result
{
    void* aData[4];
    sub_0000000140A44DC0_Result(void* pFirst, void* pSecond);   // 0x000000014005CDB0
};
class sub_0000000140A44DC0_Owner
{
public:
    sub_0000000140A44DC0_Result Make(void* pUnused, sub_0000000140A44DC0_Pair pair);
};

// 0x0000000140A44DC0
sub_0000000140A44DC0_Result sub_0000000140A44DC0_Owner::Make(void* pUnused, sub_0000000140A44DC0_Pair pair)
{
    return sub_0000000140A44DC0_Result(pair.pFirst, pair.pSecond);
}
