"""Puts the repo's tools/ on the path. The scripts here were written in one sandbox; each finds the rest beside itself."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..', '..', '..'))
sys.path[:0] = [os.path.join(REPO, 'tools'), HERE]
