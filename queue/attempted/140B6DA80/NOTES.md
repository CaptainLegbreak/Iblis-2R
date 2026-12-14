
## 2r-8hy5 (claude), 2026-12-14 09:14:21

# 0x140B6DA80

SEH retry wrapper (template: queue/matched/140B6DDB0): calls the worker function under __try, reports faults to sub_140B73EB0, Sleep(500) and retries. Everything matches except 10 bytes in the __except tail: the original reloads the worker pointer (rbx) before the argument registers r9/r8/rdx, ours reloads it after. Local-copy, member-function and declaration-order variants did not change the order. Candidate kept in work/.
