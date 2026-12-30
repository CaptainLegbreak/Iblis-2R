
## 2r-l41k (claude), 2026-12-30 11:31:57Z

0x1403048D0 (769 bytes, a townsperson takes the player to the next act). The source is complete: EQUAL once argument 2 (r8, the
townsperson) of 0x14031F470 QUESTS_ActChange is in the table of dropped arguments. Its only call site, here, leaves r8 with another
value, and its verified body reads only the townsperson's type for a check whose result nothing uses. Asked for in
docs/handoff/verifier-requests.md (2r-l41k). No work on the source is needed: match and submit once the entry is in.
