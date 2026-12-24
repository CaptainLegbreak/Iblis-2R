
## 2r-c104 (claude), 2026-12-24 01:30:32Z

# 0x140143630 UNITSND_PlayPlayerSpeech (Iblis-Codex 0x004CB9C0)

2,320 bytes, three instructions off, all in the loop of case 4 (looking for an item on inventory page 3).

Original:  mov ecx,[r14]; cmp ecx,4; jne out; mov rax,[r14+10h]; test rax,rax; je out; cmp byte [rax+55h],3; je found;
           cmp ecx,ecx; jne out; mov r14,rax; add r14,0A0h; je out; mov r14,[r14+10h]; test r14,r14; jne loop
Ours:      cmp dword [r14],4; ...; (no second test); mov r14,rax; add r14,0A0h; ...

So the original keeps the second type test (of the value it already holds, hence `cmp ecx, ecx`; 0x14033DD90 and 0x140BBA660 have one too).

- With Codex's own INVENTORY_GetNextItem (null test, `nUnitType = pItem ? type : 6`, then ITEMS_GetExtraData) and an ITEMS_GetExtraData that
  returns `&pItem->pItemData->tExtraData` without testing the data, the second test stays, as `cmp eax, eax`; then the item data is loaded
  a second time (`mov r14,[r14+10h]`) where the original reuses rax, and eax/ecx are swapped. That is the closest shape to look at.
- Tried on top: every mix of early return / nested if / ternary for the page test, the extra data and the next item, UnitIsItem before the page
  test, a data local, unsigned and enum types, a separate find function, while/do loops, an empty loop at every place in the three helpers.
- What the rest needed: the chat part as a method called on `Chat& tChat = Registry()->tChat` (a pointer or the call written out moves
  its lea), the sound id of the last call in a local, the last request's two globals `static`.
