#!/usr/bin/env python3
import json,subprocess,sys
from pathlib import Path
root=Path(__file__).resolve().parent; recs=sorted((root/"records").glob("A*"))
def verify(r):
 m=json.loads((r/"record.json").read_text()); f=r/"certificate"/(m["id"]+".blocks"); return subprocess.call([sys.executable,str(root/"tools/validate.py"),str(f),"--n",str(m["n"]),"--w",str(m["w"]),"--d",str(m["d"]),"--target",str(m["final"])])
cmd=sys.argv[1] if len(sys.argv)>1 else "help"
if cmd=="list":
 for r in recs:
  m=json.loads((r/"record.json").read_text());print(m["id"],"|",m["engine"])
elif cmd=="verify-all":
 raise SystemExit(any(verify(r) for r in recs))
elif cmd=="verify" and len(sys.argv)==3:
 r=root/"records"/sys.argv[2];raise SystemExit(verify(r))
else: print("Usage: python reproduce.py list | verify-all | verify RECORD_ID")
