struct Unk1402691F0Node
{
    void* pFirst;                           // 0x00
};

struct Unk1402691F0
{
    char unk0x00[0x08];
    Unk1402691F0Node* pNode;                    // 0x08
};

struct Array;
void sub_00000001402660B0(Array*a,unsigned long long required);   // 0x00000001402660B0

// 0x00000001402691F0
void* sub_00000001402691F0(Unk1402691F0* pThis, void** ppKey)
{
    sub_00000001402660B0((Array*)pThis->pNode, (unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
