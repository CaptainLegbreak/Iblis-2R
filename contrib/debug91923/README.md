# How the Debug build of 91923 was paired

The scripts behind `build/r91923.json` "debug", as they were run (paths are the author's; owner side, nobody else needs them).
Order: `match311.py` (functions and masked code), `dbgfn.py` and `harvest.py` (asserts and the names in them), `ev.py` and `feats.py`
(strings, calls, constants), `bridge.py` (asserts shared with 93847, the check), then `tables.py` and `link3.py` in turn until nothing new.
They read the programs from outside the repository and write only to a scratch folder.
