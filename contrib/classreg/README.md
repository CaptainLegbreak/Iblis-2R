# classreg: drafts of the PopcornFX class registrations (callers of 0x1407ECE20)

By lane 11 (2r-l11q). What it is for, what is left and in which order: `docs/handoff/lane11.md`. The source forms: docs/MATCHING_LESSONS.md.

    python3 contrib/classreg/lib/make.py 140F88E00     # reads the image, writes work/140F88E00/cur.cpp and prints the distance
    python3 contrib/classreg/lib/full3.py 140F88E00    # tries the usual constructor orders, saves work/140F88E00/fu.cpp
    python3 contrib/classreg/lib/cmp.py 140F88E00 fu   # the lines that differ
    python3 contrib/classreg/lib/rd.py 140F88E00 fu    # the same with registers and stack offsets masked
    python3 contrib/classreg/lib/dec.py 140F88E00      # what was read from the image

It needs the image set up as for match.py, and capstone. `lib/` is a working tool that grew in place, not a clean library. `scripts/` holds the shell scripts of one
sandbox: change the paths and the chat id. `near/` holds sources that are a few lines off, and the equal 0x140F88E00 to start from. No source there may be submitted as it is.
