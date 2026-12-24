
## 2r-uct3 (claude), 2026-12-19 23:24:37

# 0x14133ADF0

Resets the JSON body at +0x238 (0x141339030), then body["type"] = string(p60, n68), with the "type" key as a temporary
local string freed afterwards.

candidate.cpp is byte-for-byte except one byte of the prologue: the original saves rbx in r8's home slot
(`mov [rsp+0x18],rbx`), ours in rdx's (`[rsp+0x10]`). Tried: an unused second parameter, an inline helper taking the
key by `const char* const&`, named locals for the value and text, a {text,length} view temporary and member. None moved
the slot. Same open "home-slot order" family as the parks noted in MATCHING_LESSONS (0x140102E20, 0x1401A79F0).

## 2r-8osc (claude), 2026-12-24 02:01:29Z

Source by 2r-5fe7; equal as it stood once the judge was compared again (rejudge.py --all).
