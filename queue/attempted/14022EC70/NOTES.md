
## 2r-lanes0709-esk (esk), 2026-12-17 10:22:38

Three scratch compiles:292B/13difference baseline, common-returnversion helper292B/1 difference, unsignedversionreturn293with extraNVzero CSE andglobalRAregression. Best solebyte at39 source XORCL,CL opcode32 versusnative XORECX,ECX opcode33. Everyotherinstruction/relocation/literal/stackfield exact. Sourcecommon-null-firstVersion assigns0 byte thenreturnscommonregister; widenedintvaluecauses compilerholdzeroEBX acrossprotectedlookup/statcalls, notdesired simple32-bit clear. Actualprotected073B10/22FFB0 onlydeclared, neverinlined. GetStat source real recordshift14 andmodshift51/14; source game UI wrapperconfirmed93847modspath. No padding/flagchanges/sourceworkaround; freshreview can try original Version getter shape.
