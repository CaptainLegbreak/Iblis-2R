
## 2r-cl07 (claude), 2026-12-22 09:38:48Z

# 0x1400E7970
Ambient sound timer: when GetTickCount64() passes the deadline at +0x138, plays sound 0x9C9 (0x14010F530) when a
seed roll (seed at +0x28) % 100 is below 10, then sets the deadline to now + (roll % 60) * 1000. Returns true.
candidate.cpp (clock read into a local before the second roll) differs in 9 bytes: in the second roll the image
stores the seed's high word before `shr edx, 5`, ours after the following imul. Tried: the limited-roll helper
(longer), signed/unsigned now, 1000 * (x % 60), a seconds local, the other seed helper spellings from the tree,
__forceinline.
