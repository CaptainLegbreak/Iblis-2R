
## 2r-8hy5 (claude), 2026-12-14 09:44:40

# 1413AC510 weak-lock the target's listener, call it with two dereferenced args, release

Logic complete (try-increment loop as do/while re-reading nUses; listener vfunc slot 2 with *ppFirst/*ppSecond; release strong then weak, Destroy slot 2 / DeleteThis slot 3). Two gaps remain: the shrink-wrapped rdi save is at rsp+0x38 in the original and rsp+0x30 in ours (home-slot family), and the weak release tests `lea eax,[rdi-1]; test eax,eax` where ours folds to `cmp edi,1` (tried xadd-1==0 and _InterlockedDecrement).
