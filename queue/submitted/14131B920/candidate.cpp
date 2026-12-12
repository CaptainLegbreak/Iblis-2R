void sub_000000014131A340(void* pMember);   // 0x000000014131A340

struct sub_000000014131B920_Object
{
    char unk0x00[0x8];
    char aMember[1];                // +0x08
};

// 0x000000014131B920
void sub_000000014131B920(sub_000000014131B920_Object* pObject)
{
    sub_000000014131A340(pObject->aMember);
}
