// Accessor shape read from the disassembly.

struct Node_141317970;
struct Deleter_141317970
{
    void Delete(Node_141317970* pNode);   // 0x0000000141317970
};

struct sub_000000014131A4B0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x000000014131A4B0
void sub_000000014131A4B0(sub_000000014131A4B0_Object* pObject)
{
    ((Deleter_141317970*)pObject)->Delete((Node_141317970*)pObject->pValue);
}
