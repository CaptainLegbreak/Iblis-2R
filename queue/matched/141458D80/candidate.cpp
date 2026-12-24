struct Tree1414E9630;
struct Node_14145B000;
void sub_000000014145B000(void* pTree,Node_14145B000* pNode);   // 0x000000014145B000
struct Tree1414E9630
{
    void* pRoot;
    void* apRest[4];
    ~Tree1414E9630() { sub_000000014145B000((void*)this, (Node_14145B000*)pRoot); }
};
struct Result14145AED0 { void* apData[5]; };
struct Owner141458D80 { char pad[0xd0]; void* pSource; };
Tree1414E9630* sub_0000000141458DF0(Owner141458D80* pOwner, Tree1414E9630* pOut);   // 0x0000000141458DF0
Tree1414E9630* sub_0000000141459420(Owner141458D80* pOwner, Tree1414E9630* pOut);   // 0x0000000141459420
void sub_000000014145AED0(Result14145AED0* pResult, Tree1414E9630* pTree);   // 0x000000014145AED0
// 0x0000000141458D80
Result14145AED0* sub_0000000141458D80(Owner141458D80* pOwner, Result14145AED0* pResult)
{
    if (pOwner->pSource)
    {
        Tree1414E9630 tTree;
        sub_000000014145AED0(pResult, sub_0000000141458DF0(pOwner, &tTree));
        return pResult;
    }
    Tree1414E9630 tTree;
    sub_000000014145AED0(pResult, sub_0000000141459420(pOwner, &tTree));
    return pResult;
}
