
## 2r-lanes0406-esk (esk), 2026-12-17 03:02:18

# 1409694E0
Seven compiles. Best 223/221 B: explicit unsigned-byte name comparator plus raw bool field load from returned property fixes original 181 B opaque strcmp baseline and the extra normalized-bool register. All suffix control flow/epilogues fit; prefix still loads record owner directly into R9 instead of original owner RAX plus zero R9, and comparator literal cursor uses RDX / character R8D instead of R8 / EDX. This moves alignment and leaves 2 length bytes. Bool normalization (!=0) gave218 B with extra saved RBP; do-loop comparator204 B is worse. Reversing comparator args, separate subtract return, y-first initialization, and ternary record retrieval all inert223 B. Best is retained by tool. Inferred packed record stride44/name4/value14, owner properties3C/count44/mode30. No actual helper identity known.
Original-image compatibility: guarded runner, original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded. No execution or flag changes.
