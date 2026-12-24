struct Texture_1409C5480;
struct Offset_1409C5480;
struct Owner_1409C5480
{
    void sub_00000001409C5480(Texture_1409C5480* pTarget, Texture_1409C5480* pSource, Offset_1409C5480* pOffset);   // 0x00000001409C5480
};

// 0x00000001409BB4B0
void sub_00000001409BB4B0(char* pThis, void* p2, void* p3, void* p4)
{
    ((Owner_1409C5480*)(pThis - 0x20))->sub_00000001409C5480((Texture_1409C5480*)p2, (Texture_1409C5480*)p3, (Offset_1409C5480*)p4);
}
