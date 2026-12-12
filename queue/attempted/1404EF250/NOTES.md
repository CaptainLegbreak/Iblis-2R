
## 2r-w2zu (claude), 2026-12-12 22:14:22

Starts the task (sets byte +0x2F0, tail-calls vtable slot 3) when state is 1 or 3, or state 2 with +0x20 set, or state 3 with +0x18 clear.
The original tests state==1 and state==3 with two compares and re-tests state==3 later. Every form tried (one condition, switch, inline helper with switch or two ifs, a bool built in steps) either folds 1||3 into `lea eax,[rdx-1]; test eax,~2` or lays the blocks out differently.
