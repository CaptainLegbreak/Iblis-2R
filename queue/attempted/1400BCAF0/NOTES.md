
## 2r-lanes0406-esk (esk), 2026-12-17 08:04:30

Best257B/16 actual register/home differences, native selfRSI/endRDI/outputRAX versus ours selfRDI/endRSI/outputRCX. Capturing actual source data before clearing destination ownership fixed6 prior scheduling differences. Ordinary member Move inert; natural CopyRange returning end worsened18 and was removed. Exact operational paths: steal owned source/reset preserving source ownership tag, otherwise copy borrowed range and allocate on insufficient capacity or owned destination. No fake accesses or qualifiers/barriers.
Actual scratch compiles: 4. Original-image guarded runner/pinned compiler; SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered/missing pages fail closed. No exact.
