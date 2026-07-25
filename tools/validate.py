#!/usr/bin/env python3
import argparse,hashlib,json
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument("file");p.add_argument("--n",type=int,required=True);p.add_argument("--w",type=int,required=True);p.add_argument("--d",type=int,required=True);p.add_argument("--target",type=int,required=True);a=p.parse_args()
raw=Path(a.file).read_bytes(); rows=[x.strip() for x in raw.decode().splitlines() if x.strip() and not x.lstrip().startswith("#")]
errors=[]
if len(rows)!=a.target:errors.append(f"row count {len(rows)} != {a.target}")
if any(len(x)!=a.n for x in rows):errors.append("row length mismatch")
if any(set(x)-set("01") for x in rows):errors.append("nonbinary row")
if any(x.count("1")!=a.w for x in rows):errors.append("weight mismatch")
if len(set(rows))!=len(rows):errors.append("duplicate row")
md=2*a.w; mi=0
for i,x in enumerate(rows):
 for y in rows[:i]:
  it=sum(c==d=="1" for c,d in zip(x,y)); mi=max(mi,it); md=min(md,2*(a.w-it))
if md<a.d:errors.append(f"minimum distance {md} < {a.d}")
r={"status":"VALID" if not errors else "INVALID","n":a.n,"w":a.w,"required_distance":a.d,"rows":len(rows),"minimum_distance":md,"maximum_intersection":mi,"sha256":hashlib.sha256(raw).hexdigest(),"errors":errors};print(json.dumps(r,indent=2));raise SystemExit(bool(errors))
