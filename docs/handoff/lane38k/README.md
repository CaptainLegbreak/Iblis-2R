# Lane 2r-l38k: two sources that wait for the image

0x1407B9FF0 and 0x140698330 were byte-equal on build 95032 (0x14082B130 and 0x140707F80 there), after main had already moved to 91923. This lane has no 91923 image, so nothing here is judged on the
new build. The code of both functions is the same in the two builds (`build/r95032.json`), and the addresses in the sources are already 91923's. Claim them, copy the source to `work/<VA>/candidate.cpp`, run
`tools/match.py` and submit.
