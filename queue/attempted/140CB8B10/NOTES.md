
## 2r-6yyw (claude), 2026-12-22 11:44:45Z

# 0x140CB8B10

Lines the panel's widget up with "QuestLogPanelOriginal"/"QuestLogPanelExpansion" (by the settings byte +0x5C),
copies its scale, refreshes the panel and tail-calls 0x140CF9730. Two forms each get one half right:
- float setter (`SetScale(float, float)`): the name select is hoisted above the UI null test as in the original,
  but the string goes to r8 (original rcx) and the scale copy uses eax/xmm0 instead of xmm0/xmm1.
- Vec2 by value (candidate.cpp): the scale copy matches exactly, but the name select sinks below the UI null test.
Also tried: ternary either way, if-assignment, a FindWidget helper, a local UI pointer, getters, const-ref Vec2.
The getter that lazily initializes the settings (`if (!g) sub_14008C7B0(); return g;`) and the 16-byte rect
return with only x,y zeroed (ctor zeroing two members) are right.
