
## 2r-cx7a (claude), 2026-12-22 13:25:43Z

Two instructions differ (353 of 356 bytes): the store of the new index. The original forms its address in a register in both branches (add rcx,0xDC4 for nTab == -1, lea rcx,[rbx+0xDC4] after the search) and the shared tail is mov eax,r9d; mov [rcx],eax; ours stores through [rbx+0xDC4]. Tried a pointer chosen per branch (folded back), int& setters, memcpy, struct/union/bit-field assignment, volatile, std::atomic, placement new, barriers, At* accessors. The flags at +0xE88 are 'enabled'; nTab is read through a reference (l_nTab).
