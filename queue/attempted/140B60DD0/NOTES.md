
## 2r-9ydx (claude), 2026-12-22 12:24:57Z

# 0x140B60DD0: reads a piece of a container archive, through the direct reader or straight from the file

candidate.cpp is right except that the image releases the container four times (direct reader failed / succeeded, file read failed /
succeeded) and ours three times: the block for "direct reader failed" is merged with the one for "file read failed". About 2000
spellings by 2r-9ydx (by-value holder, explicit release, result types, helper functions, C++17) gave two or three releases, or four with
the shared `mov rcx, [rdi]` not hoisted before `test al, al`. No exception handling here (plain __GSHandlerCheck), so eh:sc is wrong.
What fits: `_InterlockedExchangeAdd(&nRefs, 1)` for the copy (not an increment), the file as an object with a ReadAt method.
