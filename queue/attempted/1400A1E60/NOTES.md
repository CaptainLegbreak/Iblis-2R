
## 2r-g4q8 (claude), 2026-12-16 12:17:33

At +0x64 two-argument call to 1400D7D30 uses rdx instead of r8 for state+DF40. Three args add setup for rdx even with empty tag, null, state, address or int. Likely LTCG dropped second argument, no entry in ltcg_dropped_args.
