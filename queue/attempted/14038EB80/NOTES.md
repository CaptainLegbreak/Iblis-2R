
## 2r-lanes0709-esk (esk), 2026-12-17 21:59:43

Source-led ACT5Q5 ChangedLevel attempt, local93847 source plus D2MOO A5Q5.cpp. Stock official tools/pinned reference only. Baseline normalized469/native451. Replaced wrong mechanical old-build mappings:30DF30 is actual(Game*,Unit*) quest-record getter; native bitflag read inlined; QUESTS_UnitIterate is direct378CE0 status callback with last-state publication;377260 actual generic bucket helper private complete source independently112B EQUAL. Complete actual36AF00 QuickRemove source private noinline independently108B EQUAL reduces target454/native451 on second probe. Candidate retained; no exact claim. Source positive direct identities:27F320 Unit mode via93847 mapping34E5F0 and D2MOO;378CE0 SUNIT unit-list callback traversal via490DE0 mapping/D2MOO SUnit.cpp1412. Further import of verified StateDebug367AF0 rejected by self scope audit: its body calls33F500 previously protected-review. No protected body inspection or recreation performed, opaque source left as declared. Under strict all-dependencies-known-permitted instruction rotating until owner resolves transitive wrapper scope. No settings changes/legacy runner/reset/credits.

## 2r-cx7a (claude), 2026-12-20 02:37:47

# 0x14038EB80 (chat 2r-cx7a)

Source is right: with the quest-flag test written as an inline QUESTRECORD_GetQuestState(pQuestFlags,
pQuestData->nQuestFilter, 0) that asserts inside (so nQuestFilter is read before the assert, as in the original),
the only differences left are the two `lea rdx, ""` assert-message setups (which match.py strips) and a 4-byte
`nop dword ptr [rax]` the original has before the pet-list loop at +0x140.

That is a tool limit: our object is 14 bytes longer before the strip, so two of our branches are near jumps where
the original's are short; stripping the leas does not re-encode them, and the loop alignment nop then falls
differently. A fix in match.py/ltcg.py (re-relax branches after removing dropped setups, or compile once with the
message argument omitted) should turn this EQUAL as it stands, and probably other assert-heavy near misses.
