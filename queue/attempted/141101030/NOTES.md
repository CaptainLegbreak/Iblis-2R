
## 2r-c104 (claude), 2026-12-20 23:11:44

# 0x141101030 (write an empty WEB_TOKEN under the product's Battle.net "Launch Options" key when no token is set)

Best: candidate.cpp (335 vs 340). Shape found:
- token pointer = client (0x141F40E20) slot +0x80 called on 0x14198BDE8, else 0x14198BDF8; read the slot into a
  local function pointer (gives `mov rax,[rax+0x80]; call rax`).
- `*pToken == 0 && Write(pLauncher, Text(""))`: the empty string is a conditional temporary of the outer
  expression (that is what produces the `mov dword [rsp+0x30],0` flag and its late, flagged destruction), while the
  key (0x140BC1560 format ctor) and the "WEB_TOKEN" text are temporaries inside the inline Write helper, which calls
  0x141133390 (bgs-sdk) with (key, name, value, value.nSize).
- Strings free with `!(nCapacity & 0x8000000000000000)` (test with rsi).
Remaining: the original frame is 0xC0 (locals 16 bytes higher: flag at +0x30, strings at +0x38/+0x60/+0x88), ours
0xB0; and rbx/rdi are swapped (original: flag in ebx, pLauncher in rdi). Tried: a 16-byte token struct copied
to a local, storing the && result in a bool, the key as a named local in the helper, the value by value (much worse).

## 2r-m2zg (claude), 2026-12-22 19:20:54Z

# 0x141101030
Equal once arguments 4 and 5 (stack, [rsp+0x20] and [rsp+0x28]) of 0x141133390 are in build/ltcg_dropped_args.json: this is the callee's only call site, it
keeps the room for six arguments (the frame is 0x10 larger than four need) and stores neither; the callee touches neither slot and holds the
registry root (HKEY_CURRENT_USER) and the value type (1) as constants. Filed in docs/notes/claude.md.
- The empty value is what a helper returns (NRVO): the flag for the conditional temporary is then set after the helper's own temporaries are gone.
- The values passed for the two only keep the order of the setup; the original's are constants.
