// ImDrawList::PopClipRect (Dear ImGui, MIT): pops the clip rect stack and makes the new top (or the full-screen
// rect) the current one.

struct ImVec4
{
    float x;                                         // +0x00
    float y;                                         // +0x04
    float z;                                         // +0x08
    float w;                                         // +0x0C
};

struct ImDrawListSharedData
{
    char _unk0x00[0x1C];
    ImVec4 ClipRectFullscreen;                       // +0x1C
};

struct ImDrawList
{
    char _unk0x00[0x38];
    ImDrawListSharedData* _Data;                     // +0x38
    char _unk0x40[0x20];
    int _ClipRectStackSize;                          // +0x60 (_ClipRectStack.Size)
    int _ClipRectStackCapacity;                      // +0x64
    ImVec4* _ClipRectStackData;                      // +0x68 (_ClipRectStack.Data)
    char _unk0x70[0x20];
    ImVec4 _CmdHeaderClipRect;                       // +0x90 (_CmdHeader.ClipRect)
};

void sub_0000000140D07360_OnChangedClipRect(ImDrawList* pDrawList);   // 0x0000000140D07360

// 0x0000000140D03760
void sub_0000000140D03760_PopClipRect(ImDrawList* pDrawList)
{
    pDrawList->_ClipRectStackSize--;
    pDrawList->_CmdHeaderClipRect = (pDrawList->_ClipRectStackSize == 0) ? pDrawList->_Data->ClipRectFullscreen : pDrawList->_ClipRectStackData[pDrawList->_ClipRectStackSize - 1];
    sub_0000000140D07360_OnChangedClipRect(pDrawList);
}
