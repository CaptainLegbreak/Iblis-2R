
## 2r-cl07 (claude), 2026-12-22 07:40:01Z

# 0x140CB8560 notes (2r-cl07, Dec 22)

Returns false while the UI's "QuestLogSpeechPanel" is showing (widget+0x51). Otherwise it walks the 6 quest slots at this+0x39E (0x13C bytes each: speech id +0, quest byte +3, active dword +0xA). For each active slot whose quest widget (sub_140CB6DF0(this, quest)) has +0xAB0 set and whose speech is not 0xE8C or 0xE8D, it writes the speech to *pSpeech (when non-null) and returns true.

candidate.cpp is 4 bytes off: only the shrink-wrapped epilogue order differs. The original restores rbx then rdi, ours rdi then rbx; the saves, the registers and everything else are equal. The loop has to be an inline helper after the early panel check (flat code saves rbx/rdi in the prologue). Tried __forceinline, a second helper for the panel check, continue-style and && conditions, and pointer, unsigned and do-while loops. The pointer loops change the registers, the others leave the order alone. Possibly the PGO split-unwind case from MATCHING_LESSONS (2026-12-19): check whether this function has chained .pdata.
