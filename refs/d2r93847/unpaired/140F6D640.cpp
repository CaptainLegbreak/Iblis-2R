// The handle 0x140A48DF0 gives for the object at +0xD8, or null without one; returned through the result pointer.
// Written from the disassembly.

void sub_0000000140A48DF0(void* pObject, void** ppResult);   // 0x0000000140A48DF0

struct sub_0000000140F6D640_Object
{
    char _unk0x00[0xD8];
    void* pD8;                                       // +0xD8
};

// 0x0000000140F6D640
void** sub_0000000140F6D640(sub_0000000140F6D640_Object* pObject, void** ppResult)
{
    if (pObject->pD8)
        sub_0000000140A48DF0(pObject->pD8, ppResult);
    else
        *ppResult = nullptr;
    return ppResult;
}
