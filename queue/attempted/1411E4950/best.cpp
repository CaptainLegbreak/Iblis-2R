struct Message_1411E4950;
struct Default_1411E4950
{
    char pad00[0x18];
    void* pFirst;    // 0x18
    void* pSecond;   // 0x20
};
extern Default_1411E4950* g_0000000141E0FD48;   // 0x0000000141E0FD48
struct Node_1411E4950 { void* p0; void* p8; };
struct Inner_1411E4950
{
    Node_1411E4950* pNode;
    unsigned char* Get(unsigned char* pOut);   // 0x0000000140A6CCA0
};
unsigned char* sub_000000014118E0E0(int nField, void* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411F7920(int nField, void* pMessage, unsigned char* pTarget);   // 0x00000001411F7920

struct Message_1411E4950
{
    void* p0;
    Inner_1411E4950 tInner;   // 0x08
    unsigned int nFlags;      // 0x10
    void* pFirst;             // 0x18
    void* pSecond;            // 0x20
    unsigned char* Serialize(unsigned char* pOut);
};

// 0x00000001411E4950
unsigned char* Message_1411E4950::Serialize(unsigned char* pOut)
{
    if (static_cast<unsigned char>(nFlags) & 1)
        pOut = sub_000000014118E0E0(1, pFirst ? pFirst : g_0000000141E0FD48->pFirst, pOut);
    if ((nFlags >> 1) & 1)
        pOut = sub_00000001411F7920(2, pSecond ? pSecond : g_0000000141E0FD48->pSecond, pOut);
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
