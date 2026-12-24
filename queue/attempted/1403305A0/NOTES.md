
## 2r-lanes0406-esk (esk), 2026-12-19 14:35:47

# GetGroundRemovalTime,2r-lanes0406-esk
Whole primaryGameItems3685+completeDropItem actionStamp caller corroborates pure ordinary game timeout role. Quest-item helper26FDA0 matched, ItemRecord25BCE0 matched, actualgoldstat14 Value/Cost getters fullStatsEx source, socket type53 IsA273980 known. All direct deps positive; no networking/protection body work. ActualGame.frame170/Unit.itemData10/stats88/version1BD source layouts retained. Quality current explicit switch4=>30000,5..9=>45000 is equivalent primary interval; allgold threshold10000 and default15000 logic retained.
Four bounded substantive bodies: first faithful canonical byteQuest return/sourceStatsExValue417normalized/native416. This is NOT isolated1B near: ownCOFF/officialBRIEF diagnostics show TEST AL/nativeEAX plus game-frame snapshot/register phase across finalGetTotal. Explicit physicalEAX view is independently source-proven by matched26FDA0 MOVZX-return body, canonicaldeclaration retained, but combined currentframe snapshot/helper ternary457 worse; normalif-return421; joinedzero-value/nullguard source421 inert. These are archived only; first417 restored (no ABIview in retainedsource). No fake clobber/purity attributes, forcedpadding, flags/settings/checker changes or weakened actualassertions. Switch table alignment also differs after unchanged7Bretail dropped-message setup; no sole-normalizer-blocker/parity claim, no workaround.
A future solve needs actual fullGetTotal/FindIndex private-chain parity or a source-level frame/value lifetime boundary, not predicate/RA grammar. No helperbody reconstructed as a clobber stub.

## 2r-l35k (claude), 2026-12-24 03:17:48Z

## 2r-l35k, 2026-12-24
- Declaring 0x14026FDA0 as returning int (with `// iblis: differs`) gives the original's `test eax, eax` after it.
- What is left is in the gold branch (item type 4, stat 14 > 10000): the original reads the game frame (`mov ebx, [rdi+0x170]`)
  right after the call to 0x1400F94C0 and before the null test of its record and the call to 0x140250F10, once for both results.
  That needs the linker's knowledge that those lookups write nothing. `__declspec(noalias)` on 0x1400F94C0 plus the frame in a local
  moves the load but also re-reads the stat list (393 B); spelling the branch out by hand gives 441 B. Not solved.
