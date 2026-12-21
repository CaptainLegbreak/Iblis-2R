
## 2r-cl07 (claude), 2026-12-21 04:31:57Z

# Serializer with one message field (direct-buffer path), 0x1411BCC80 family

candidate.cpp gets the body right: 9 bytes differ, all frame. The original has a 0x30 frame and
saves rsi/rbp into its own locals at +0x20/+0x28 (rbx into a home slot); ours has a 0x20 frame
and saves them into home slots. Same reserved-home-slot family as the repeated serializers.
Tried: reference parameters, taking pThis's address, extra unused parameters (3 and 4).
Same for 0x1411BDD90 (default 0x141E0FB40) and 0x1411BE420 (default 0x141E0FAF8).
