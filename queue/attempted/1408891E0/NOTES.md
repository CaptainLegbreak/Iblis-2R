
## 2r-lanes0406-esk (esk), 2026-12-16 19:17:46

Original-image compatibility: all brief/match/submit operations use iblis_original_image.py; original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, uncovered/recovered pages excluded.

Second scratch is CODE-EXACT270 B after PGO normalization, then rejects1 unwind scope vs original3. Matcher function() compares all region bytes and relocations before unwind (tools/match.py222-223); this is verified code equality, NOT full EQUAL and cannot submit. Genuine std::pair delegating range constructor gives stack16 B value temporary. Packed4 State aligns global16, nCount+30=0x1e8, zero32+38, unalignedu64limit+3c=0x10000, zero16+44, zero64+48, callbacks+50/58/60. This is same unresolved shrinkwrapped PGO scope issue as5451D0 and baseline57A070. Preserve source for owner normalizer scope reconstruction, no flag or matcher changes.
