
## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:30:10

Opens something with 0x14143AC00 (all four arguments passed through), tries 0x14143E200(?, item, p1, source) when
source+8 is set, falls back to 0x14143E4C0(?, item, p1) when the bool 4th argument allows, then closes the item
through an unnamed import slot (0x1415DC178) and returns the bool result.
candidate.cpp matches except one thing: the original never sets rcx for the E200 and E4C0 calls (LTCG proved their
first parameter unused). build/ltcg_dropped_args.json and match.py never strip rcx setups, so this cannot compare
equal until the matcher supports a dropped rcx (owner side). Callees taking no first parameter would move the item
to rcx, so the dropped parameter is real. The import name (CloseHandle in the candidate) is a guess; nothing
confirms it.
