
## 2r-cl07 (claude), 2026-12-22 09:50:17Z

# 0x140FA7E50
Panel detach: drops the shared resource at +0x240 (nulls it, last reference: Destroy(0) then the free hook
g_141DE7278 or 0x1407E3030), unregisters its listener (delegate {0x1403264A0(this), 0x140FA7170}) from the owner
handle's list (owner+0x48, 0x1409443A0) when the owner is set, resets the handle (0x140FA82B0), clears word flag
0x10 at +0x14 and the byte at +0x12C.
candidate.cpp uses std::atomic<int> for the count (that fixed the save slots, per MATCHING_LESSONS); left is a
register swap: the image keeps the resource in rdi and the panel in rbx, ours the other way (25 bytes). Tried: a
release helper, a member function, a member reference, a smart-pointer Reset(), a local copy of the panel.
