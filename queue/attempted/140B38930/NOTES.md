
## 2r-cl07 (claude), 2026-12-22 13:44:32Z

# 0x140B38930

Result: ours 335 bytes vs 337; the blocks, branches and stores line up except where the three result stores merge.
Read-file request step result handler (request struct of 0x140B39D20/0x140B37530; owner +0x2A8 progress callback, +0xA00 work queue with Post at vtable +0x10). Clears +0xC0, then by error code: 0 = done unless data is still outstanding (state 0xF, and kind 3 finishes through 0x140B39D20); 6 = state 0xA and requeue; 7 = state 6 if a repair source (+0xD8) exists, else retry (re-size through 0x140B37530 when mode +0xB8 is 1, state 9); 8 = progress "read_file.repair.start" at 1.0, then state 8 or retry; anything else is the final result. A final result r is stored at +0x30 as (needs-data +0xA0 ? (r ? r : 0xE) : r); then state 0x10, +0x31 = 0 and the completion callback (+0x20)(+0x28, owner, +0x18) as a tail call. Requeue posts 0x140B37A70 with the request.
The candidate uses gotos to reproduce the image's block order (default, 8, 7, retry, 6, post, 0, done); a plain switch merges the state stores into one.
Open: the image keeps three separate +0x30 stores (dl, al, cl); ours computes all three in dl and shares one store. Tried: per-path Finish, local for the 0x140B39D20 result, volatile/enum state, several switch orders, SetResult forms (the `if (bNeedData && !n) n = 0xE` form gives the image's cmove).
The 0x140B2CA70 third argument is a listed dropped argument (r8 not set in the image).
