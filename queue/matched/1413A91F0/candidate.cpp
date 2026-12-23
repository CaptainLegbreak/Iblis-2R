// Accessor shape read from the disassembly.

struct Node_1413A66B0;
struct Deleter_1413A66B0
{
    void Delete(Node_1413A66B0* pNode);   // 0x00000001413A66B0
};

struct sub_00000001413A91F0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x00000001413A91F0
void sub_00000001413A91F0(sub_00000001413A91F0_Object* pObject)
{
    ((Deleter_1413A66B0*)pObject)->Delete((Node_1413A66B0*)pObject->pValue);
}
