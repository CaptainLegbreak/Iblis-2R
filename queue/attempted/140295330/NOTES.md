
## 2r-lanes0709-esk (esk), 2026-12-17 10:29:36

One scratchcompile300raw/293afteractual7BFOGmessage removal, same native293. ONLY8differentbytes inloop NOPpaddingat74..7F. Rawcandidate.obj has native twoNOPs4+8 atsameoffsets. tools/ltcg.py normalizer rebuildsALL alignmentruns viaNOPS_FOR(longest-first), evenwhenlength/startunchanged; it converts thisraworiginalrun into single12B prefixNOP. No droppedsetup precedesloop, so no reason toregenerateunchangedrun. Mainfunction, callees, operands, flags, sourceversion/state-list behavior allotherbytes equal. Parent notified ownernormalizerfix candidate: preserveoriginalNOPbytes whenrunpositionandlengthunchanged. No sourceworkaround/editsharedtools. Protected252850onlydeclared. Needfreshmatch afterownerfix beforeanyEQUAL/submission.
