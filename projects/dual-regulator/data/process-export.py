import numpy as np,pandas as pd,json,zipfile
from pathlib import Path
import argparse
parser=argparse.ArgumentParser(description="Process zipped LTspice voltage export.")
parser.add_argument("source_zip",type=Path)
parser.add_argument("output_directory",type=Path)
args=parser.parse_args()
root=args.output_directory
(root/'data').mkdir(parents=True,exist_ok=True)
src=args.source_zip
grid=np.linspace(0,.02,2001)
overview=np.full((len(grid),4),np.nan)
overview[:,0]=grid
zooms={'startup-detail':(.004446,.004470), 'steady-detail':(.01995,.02)}
traces={k:[] for k in zooms}
prev=None; total=0; extrema_min=np.full(3,np.inf);extrema_max=np.full(3,-np.inf)
ssmin=np.full(3,np.inf);ssmax=np.full(3,-np.inf);integral=np.zeros(3);endpoints=np.array([.015,.02]); time_min=1;time_max=0
with zipfile.ZipFile(src) as z,z.open(z.namelist()[0]) as f:
 for c in pd.read_csv(f,sep='\t',chunksize=500000):
  a=c.to_numpy(dtype=float);total+=len(a)
  if prev is not None:a=np.vstack([prev,a])
  prev=a[-1:]
  t=a[:,0]; y=a[:,1:]
  time_min=min(time_min,t[0]);time_max=max(time_max,t[-1])
  extrema_min=np.minimum(extrema_min,y.min(0));extrema_max=np.maximum(extrema_max,y.max(0))
  mask=(grid>=t[0])&(grid<=t[-1])
  for j in range(3):overview[mask,j+1]=np.interp(grid[mask],t,y[:,j])
  for k,(lo,hi) in zooms.items():
   m=(t>=lo)&(t<=hi)
   if m.any():traces[k].append(a[m])
  lo=max(.015,t[0]);hi=min(.02,t[-1])
  if hi>lo:
   ix=(t>lo)&(t<hi)
   tx=np.r_[lo,t[ix],hi]
   v=np.vstack([np.array([np.interp(lo,t,y[:,j]) for j in range(3)]),y[ix],np.array([np.interp(hi,t,y[:,j]) for j in range(3)])])
   ssmin=np.minimum(ssmin,v.min(0));ssmax=np.maximum(ssmax,v.max(0));integral+=np.sum(np.diff(tx)[:,None]*(v[1:]+v[:-1])/2,axis=0)
assert np.isfinite(overview).all(), (time_min,time_max)
def save(name,a):
 # Source order time, v3v3, v5, vin; output reorder
 a=a[:,[0,3,2,1]]
 np.savetxt(root/'data'/f'{name}.csv',a,delimiter=',',header='time_s,vin_v,v5_v,v3v3_v',comments='',fmt='%.10g')
 return a
save('startup-resampled',overview)
stats={'raw_rows':total,'time_range_s':[time_min,time_max],'column_order':['v3v3','v5','vin'],'raw_min_v':extrema_min.tolist(),'raw_max_v':extrema_max.tolist(),'steady_min_v':ssmin.tolist(),'steady_max_v':ssmax.tolist(),'steady_pp_v':(ssmax-ssmin).tolist(),'steady_time_weighted_avg_v':(integral/.005).tolist(),'zoom_counts':{}}
for k,ls in traces.items():
 a=np.concatenate(ls);_,i=np.unique(a[:,0],return_index=True);a=a[i];stats['zoom_counts'][k]=len(a);save(k,a)
(root/'data/raw-analysis.json').write_text(json.dumps(stats,indent=2))
print(json.dumps(stats,indent=2))
