# Lane 13: search, generators and near misses (chat 2r-l13k, December 2026)

- `near/`: 105 unfinished sources with scores, start with its README.
- `search/`: the variant search (perm.py, farm.py, mut.py ...). Below is how to set it up.
- `scripts/`: small helpers. `ev.py` is the most useful one: it ranks dozens of hand-written variants in two seconds.
- `gen/`: text generators. `skill_blocks.py` and `skills13.py` to `skills15.py` for skill and AI functions, `json_.py` and `four.py` for the save files,
  `props.py` for property tables.
- `oneof-statics/`: the ten oneof message descriptions, on hold.
- `dropped-args-wanted.md`, `noalias-leads.txt`: evidence lists.

The scripts have fixed paths from my sandbox: repo /home/claude/iblis-2r, scripts /root/s, search /root/s/perm. Same places, no edits needed.
Folder names in the text below (`perm/`, `fix/`) are those of the shared project folder; here perm/ is `search/`.


Takes the best released source of a function, makes small edits (statement order, temporaries, inlined locals, local types, loop
and condition forms, `std:c++17`...), compiles 32 variants per compiler start and climbs towards the image.
Every hit is then judged by tools/match.py as usual. About 5 to 20 seconds a function on one core, no reading needed.
First runs: 9 of the first 97 released functions EQUAL.

Setup (once): copy this folder's perm/*.py to /root/s/perm/ and polish.py, harvest.sh, incfix.py, cyc.sh, claim.sh, sub.sh, submit.sh to
/root/s/ (paths are fixed), `touch /root/s/hold.txt`, set your chat id in the .sh files (they say 2r-l13k), and
`pip install --break-system-packages tree-sitter tree-sitter-cpp`.

    cd /root/s/perm
    awk 'NR%9==K' list.txt > mine.txt             # K = your part, see the end of new-lane-brief.md
    nohup python3 farm.py out.jsonl 96 4 mine.txt > farm.log 2>&1 &      # 96 variants each; touch STOP to end it
    python3 st.py /root/s/perm/out.jsonl          # what it solved; INCONSISTENT ones only need names
    /root/s/harvest.sh /root/s/perm/out.jsonl     # tidy, claim, logged match, submit (refuses non-unit and unreviewed arguments)

Read the diffs before harvesting (`diff queue/attempted/<VA>/best.cpp work/<VA>/permok.cpp`). Drop a hit that leans on dead or
meaningless code: put its address in /root/s/hold.txt and harvest.sh leaves it out. INCONSISTENT hits are renamed to the tree's names where
that is all they need. A run needs the lane alive: background jobs stop when the chat goes quiet.

**Changed 08:20 UTC after the verifier's review: copy perm/*.py again before your next run.**
- Off: the edits that guess a return type or a field type, parameter types, `__restrict` and the volatile read. Local variables may still change type.
- A hit is refused (result `UNCLEAN <why>`, not counted as solved) when it brings a new warning about an uninitialised or unused local
  (C4700 C4701 C4703 C4101 C4189 and a few more) or repeats a store for nothing. The search then goes on looking for a clean one.
- The tidy step drops locals that are no longer used and inlines temporaries that are used once.
- `chk.py VA...` runs the same test on a candidate that is already submitted, against its old source in /root/s/bases/<VA>.cpp.
- Hits found before this change must be searched again, or checked by hand. If one only worked through a banned edit, look for the real
  idiom: 0x1409A5470 wanted a `memset` of 8 bytes (`xor eax,eax; mov [rcx+8],rax`), not another return type.

- submit.sh was fixed at 08:31 UTC: match.py counts arguments from 1, the table from 0, so it wrongly refused (or let through) dropped-argument
  matches. Copy it again.

- **11:55 UTC:** claim.sh and submit.sh use the repo's batch commands (one push for the whole list); one.sh is no longer needed. farm.py skips library code, and
  list.txt has `-` where libcurl, ICU or PopcornFX functions (and the two address ranges still being settled) stood, so your NR%9 part stays the same.
  Copy farm.py, claim.sh, submit.sh, cyc.sh and make your list again.
- **Pushes (coordinator, 08:58 UTC):** submit about 10 functions in one push, or what you have every 15 minutes. submit.sh takes all its arguments in one
  push, so give it the whole batch; cyc.sh claims and submits its whole list that way (a claim holds 7 at most). one.sh pushes per function:
  only for functions this chat attempted before, which `claim.py --list` refuses and `--va` allows.

## Generators for protobuf messages (09:00 UTC)

- `pblbs.py VA`: ByteSize of a **lite** message (has-bits at +0x30, unknown fields as a string), read from the code by running it. It is
  tools/pbdecode.py with the lite layout; `lb.sh VA...` tries its modes and compares (`work/VA/ok.cpp` is the hit). 40 of 43 open ones matched.
  `shim/unicorn/` stands in for the Unicorn package with a small interpreter over capstone, so nothing has to be installed:
  `PYTHONPATH=/root/s/shim python3 tools/pbdecode.py VA --try` works too.
- `mfgen3.py VA name` / `gg.sh VA...`: MergeFrom with one or more repeated message fields merged inline (two CHECKs), needs `std:c++17`.
  What it leaves is one byte in about half of them: the SIB order of the element load (`[rdx+rbx]`), open.
- `pv.py VA variants.py`: scores hand-written variants in bulk; `rechk.sh VA`: compares a waiting submission against the tree as it is now
  (do this when two functions of yours call each other: the callee gets its verified name first).

- `twin.py out.jsonl 192 4 pairs.txt`: ports a solved near twin ("VA TWIN" lines), fits its numbers, then searches.
- `mfgen2.py VA name`: contrib's mfgen.py with the string capacity as a 63-bit and a 1-bit field. That is what decided r12
  against r15 in protobuf MergeFrom functions with two or more strings (24 solved, 11 of them released 3 times or more).

**How many variants:** 12 of the first 17 hits came in the first 32 variants, 3 more by 192. So go through your whole part at 96 first, then
run it again with another output file, a larger number if it is worth it.

## The string-capacity form (solved and submitted, copy from any of these)

    struct ProtoString_1413B9650 {
        char* pData; unsigned long long nSize;
        unsigned long long nCapacity : 63; unsigned long long bInline : 1;   // bInline set: pData is the local buffer
        char aInline[0x10];
        ProtoString_1413B9650() { nSize = 0; pData = aInline; nCapacity = 15; bInline = 1; aInline[0] = 0; }
    };

Merge functions: 140738C20 140745DE0 140750790 140D754D0 140D77D30 140D795A0 140D7A950 140D7D160 140D7E9D0 1412684B0 14126D280 1413C8410 1413D2FB0 1413DA070 1413DED70 1413FA8D0 1413FADB0 141407600 141408600 1414108A0 141411040 1414118C0 141421100 141421A60 141433DC0 141525B10 
Other shapes: 140C31A80 1413F8080 141271720

## 13:40 UTC: closest solved match for every open function, and tricks that decided a match

`near.py > near.txt` (10 seconds) finds the closest solved function for each open one by overlap of normalized instructions
(`TH=.45` threshold, `CAP=600` to count common sequences too). Make "VA TWIN" lines of it for `twin.py`, then finish the close ones by
hand from `work/VA/n1.cpp`. Run it again every few hours: the solved set grows. First two lists (360 pairs): 45 solved, most by
hand edits of field offsets, extra calls and constants in the ported source.

`mt.py VA --scratch --src file` is match.py with extra unused arguments from /root/s/extra.txt ("callee arg"), for trying only.
`bscan.py 'bytes regex'` lists solved functions that contain a byte sequence, which is the fastest way to find how someone got a certain form.

- **One byte off in an address (`[rbx+rdx]` for `[rdx+rbx]`), or two registers swapped:** the choice depends on which values have
  names. Give an argument its own local (`auto pValue = from.f_40; set_40(pValue);`), or read two fields through the same view struct.
  In protobuf code first add the switched-off index checks in `Get` (`while (false) GOOGLE_CHECK(index >= 0)` and `< size()`): the compiler
  counts their temporaries, which is also why a CHECK flag is 0x10 where ours says 4.
- **`xor edx,edx` shared by all zero stores, and a buffer cleared before it is filled:** make_shared of a message does
  `memset(&tObject, 0, sizeof(tObject))` and then runs the constructor (0x141405640).
- **Loop over children, loads after the stores before it:** write a range-for over a small `{pointer, count}` struct with begin() and end().
- **`return child && ...` with a separate exit for null:** keep a `bool result = false;` and nested ifs (0x1401EBB30).
- **Static object built at first use, all zero:** plain `= nullptr` stores to each field in the initialiser (0x14131BF80).
- **Quest or item flag tests that end in `xor eax,eax; test eax,eax; setne al`:** an inline helper that returns the masked bits, one
  `if (...) return 0;` per test, compared with 0 by the caller (0x140297EA0).

Wanted unused arguments with every call site: dropped-args-wanted.md. Sources that wait for them or for the matcher: fix/.
