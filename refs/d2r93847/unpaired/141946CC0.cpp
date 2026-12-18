// 0x0000000141946CC0  (D2R-only)
// Looks up the object's root entry: when its tree at +0x180 is not empty, the value (+0x08) of the node that
// 0x1402E4050 finds from the tree's root; otherwise null. Written from the disassembly.

struct TreeNode141946CC0
{
    void* pKey;                                        // +0x00
    void* pValue;                                      // +0x08
};

struct Tree141946CC0
{
    unsigned char pad00[0x10];
    void* pRoot;                                       // +0x10
    unsigned long long nCount;                         // +0x18

    TreeNode141946CC0* sub_00000001402E4050(void* pRoot);   // 0x00000001402E4050
};

struct Object141946CC0
{
    unsigned char pad000[0x180];
    Tree141946CC0 tTree;                               // +0x180

    void* sub_0000000141946CC0();
};

// 0x0000000141946CC0
void* Object141946CC0::sub_0000000141946CC0()
{
    if (!tTree.nCount)
        return nullptr;

    Tree141946CC0* pTree = &tTree;
    return pTree->sub_00000001402E4050(pTree->pRoot)->pValue;
}
