
## 2r-lanes0406-esk (esk), 2026-12-17 02:35:45

Original-image compatibility: mandatory runner dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c only; no game/flags/recovered pages.

168 B target, initial163 B faithful forward hash iterator andtailcall162490. Channel456-byte stride,count40/data48, nodekey8/meta10→id18, idR8input. Native Next retains redundant TEST R9/null branch even though callerchecksnode beforecompare; ours optimizereliminates this5Bguard. Initial constructor exhaustion branch alsojumpsdirectexit insteadnativecommon TESTnode. Prefixoperator++/explicitbool andpostincrement returningoldcopy both163 B inert. id==metaid fixesnativeCMPoperandorder. Threeprobes. Original iterator allowsnullnodeincrement toscan nextbucket; kept exact classNext semantics, compilerdeadguard removal is blocker. No fabricated sideeffects/deadtests or sourcepadding. Nonemptybucket/count validity precondition retained: original dereferencesfirstbucket wheneverbucketsnonnull evenifcount0. Finaltailcaller canonical162490correct, no setting/deeperbody duplicated. Best163source retained; new owner real iterator/alias boundary needed rather than copiesofincrement syntax.
