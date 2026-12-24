# Lane 2r-l38k: three sources that wait for the image

0x1407B9FF0 and 0x140698330 were byte-equal on build 95032 (0x14082B130 and 0x140707F80 there), after main had already moved to 91923. This lane has no 91923 image, so nothing here is judged on the
new build. The code of both functions is the same in the two builds (`build/r95032.json`), and the addresses in the sources are already 91923's. Claim them, copy the source to `work/<VA>/candidate.cpp`, run
`tools/match.py` and submit.

0x140694D70 is the one the verifier sent back for its barrier. The source here has no barrier and no noalias, and was byte-equal on 95032 (0x1407049C0 there), judged with the tree of a5941b9cfb. The same change
alone isn't enough for 0x140526AD0, 0x140528000 and 0x1408EF370 (lane 2r-l31k): their closures are larger than 8 bytes and get a stack slot for each walk. They most likely need their visitors' own bodies first.
