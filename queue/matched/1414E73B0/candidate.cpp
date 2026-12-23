struct Tree1414E9630;
struct Node_1414E9630;
void sub_00000001414E9630(void* pTree,Node_1414E9630* pNode);   // 0x00000001414E9630
struct Tree1414E9630
{
    void* pRoot;
    void* apRest[4];
    ~Tree1414E9630() { sub_00000001414E9630((void*)this, (Node_1414E9630*)pRoot); }
};
struct Result1414E9500 { void* apData[5]; };
struct Owner1414E73B0 { char pad[0xd0]; void* pSource; };
Tree1414E9630* sub_00000001414E7420(Owner1414E73B0* pOwner, Tree1414E9630* pOut);   // 0x00000001414E7420
Tree1414E9630* sub_00000001414E7A50(Owner1414E73B0* pOwner, Tree1414E9630* pOut);   // 0x00000001414E7A50
void sub_00000001414E9500(Result1414E9500* pResult, Tree1414E9630* pTree);   // 0x00000001414E9500
// 0x00000001414E73B0
Result1414E9500* sub_00000001414E73B0(Owner1414E73B0* pOwner, Result1414E9500* pResult)
{
    if (pOwner->pSource)
    {
        Tree1414E9630 tTree;
        sub_00000001414E9500(pResult, sub_00000001414E7420(pOwner, &tTree));
        return pResult;
    }
    Tree1414E9630 tTree;
    sub_00000001414E9500(pResult, sub_00000001414E7A50(pOwner, &tTree));
    return pResult;
}
