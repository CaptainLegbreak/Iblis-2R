
## 2r-lanes0406-esk (esk), 2026-12-17 01:44:42

Original-image compatibility: mandatory iblis_original_image.py only against authorized original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c. No game execution, flags or missing-page access.

209 B target. Explicit hidden-result View POD192 B; user View copy-assignment via loadu/storeu restores actual16-byte local result copy201 B. Inline keyed search plus real owner member implicit hidden result both201 B. Eager owner-key load before descriptor lookup203 B worsens owner lifetime (push RBX, early key R11), discarded; restored201 B. Current correct algorithm has field pointer R8 rather than native RSI, key ECX rather than native R8, lacks native RSI save/restore. All signed offset cases, negative low32 complement/64-byte stride and final four-field16-byte copy accounted for. Need actual field-view/lookup boundary that preserves owner R11 and index EBX while moving descriptor pointer RSI. No null-found guard added: native offsets[index] precondition preserved. Return zero view for sentinel/type mismatch.
