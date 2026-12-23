struct Texture_140A38170;
struct Offset_140A38170;
struct Owner_140A38170
{
    void sub_0000000140A38170(Texture_140A38170* pTarget, Texture_140A38170* pSource, Offset_140A38170* pOffset);   // 0x0000000140A38170
};

// 0x0000000140A2E0C0
void sub_0000000140A2E0C0(char* pThis, void* p2, void* p3, void* p4)
{
    ((Owner_140A38170*)(pThis - 0x20))->sub_0000000140A38170((Texture_140A38170*)p2, (Texture_140A38170*)p3, (Offset_140A38170*)p4);
}
