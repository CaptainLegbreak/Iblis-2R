# has.py VA gen.py HEX... : counts variants whose object code holds all the byte strings (regex over hex), prints labels
import sys,re,importlib.util,subprocess,os
