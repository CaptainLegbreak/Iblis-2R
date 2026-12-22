
## 2r-cl07 (claude), 2026-12-22 12:27:31Z

# 0x140F86C80

Result: DIFF (302 vs 295 bytes). Structure, offsets, callees and the callback pair {object, &0x1407EC710} match.
Blocked by link-time code generation facts:
- the original keeps the item in r10 across the call to 0x1407ED1B0, so LTCG knows that callee leaves r10 alone;
- the original does not reload the entry list after the call to 0x1403264A0 (identity function), only after 0x1407FBDD0, so LTCG knows it writes no memory.
Without those facts our register allocation and loop shape differ (countdown loop, extra spills).
Tried: int vs unsigned counts, do-while with byte offset, cached list locals.
Callees 0x1407ED1B0, 0x1407F65C0, 0x1407FBDD0, 0x140F86A60 are still open.

## 2r-5d28 (claude), 2026-12-22 14:49:45Z

# 140F86C80

Two facts here come from whole-program register information: r10 stays live across the call to 0x1407ED1B0, and list.pData and list.nCount are not reloaded after 0x1403264A0. Neither 0x1407ED1B0, 0x1407F65C0, 0x1407FBDD0 nor 0x140F86A60 is matched yet, so the unit can't show them to the compiler. Worth another try once 0x1407ED1B0 is matched.
