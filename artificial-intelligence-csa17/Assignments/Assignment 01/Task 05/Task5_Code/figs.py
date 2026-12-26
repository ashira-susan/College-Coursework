import json, math, matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'Liberation Serif','font.size':12,'axes.titlecolor':'#1F3864'})
R=json.load(open('growth.json'))
C={'BFS':'#1F5FA8','UCS':'#D9730D','IDDFS':'#2A8A57'}; M={'BFS':'o','UCS':'s','IDDFS':'^'}
N=sorted({r['n'] for r in R}); g=lambda a,k:[r[k] for r in R if r['alg']==a]
def save(n): plt.tight_layout(); plt.savefig(n,dpi=220,bbox_inches='tight'); plt.close()
def logx(ax,t,y=None):
    ax.set_xscale('log'); ax.set_xlabel('States n'); ax.set_title(t,fontsize=12); ax.grid(alpha=.25)
    if y: ax.set_ylabel(y)

# notation: f(d) = successors of BFS on a ternary tree, g(d) = 3^d
d=list(range(1,9)); gd=[3**i for i in d]; f=[sum(3**k for k in range(1,i+1)) for i in d]
fig,axs=plt.subplots(1,3,figsize=(9,2.9))
for ax,(t,lines) in zip(axs,[('Big-O: upper bound',[(1.5,'--','#D9730D','1.5 g(d)')]),
    ('Big-Omega: lower bound',[(1,':','#2A8A57','1 g(d)')]),
    ('Big-Theta: both bounds',[(1.5,'--','#D9730D','1.5 g(d)'),(1,':','#2A8A57','1 g(d)')])]):
    ax.plot(d,f,color='#1F5FA8',lw=2.2,label='f(d)')
    for k,ls,col,lab in lines: ax.plot(d,[k*x for x in gd],ls,color=col,lw=1.8,label=lab)
    if len(lines)==2: ax.fill_between(d,gd,[1.5*x for x in gd],color='#1F5FA8',alpha=.12)
    ax.set_yscale('log'); ax.set_title(t,fontsize=12); ax.set_xlabel('d'); ax.legend(frameon=False,fontsize=10); ax.grid(alpha=.2)
save('f_notation.png')

n=[10**(x/10) for x in range(10,61)]
fig,ax=plt.subplots(figsize=(6.4,3.4))
for lab,fn,col in [('1',lambda x:1,'#777'),('log n',math.log2,'#2A8A57'),('n',lambda x:x,'#1F5FA8'),
                   ('n log n',lambda x:x*math.log2(x),'#D9730D'),('n²',lambda x:x*x,'#B03A2E')]:
    ax.plot(n,[fn(x) for x in n],color=col,lw=2,label=lab)
logx(ax,'Common growth classes','Operations'); ax.set_yscale('log'); ax.legend(frameon=False,ncol=5,fontsize=10); ax.set_ylim(.5,1e14); save('f_classes.png')

def lines(key,scale,name,title,ylab,extra=None):
    fig,ax=plt.subplots(figsize=(6.4,3.3))
    for a in C: ax.plot(N,[v*scale for v in g(a,key)],marker=M[a],color=C[a],lw=2,label=a)
    if extra: extra(ax)
    logx(ax,title,ylab); ax.set_yscale('log'); ax.legend(frameon=False,fontsize=10); save(name)
lines('ms',1,'f_time.png','Worst-case time (unreachable ward)','Milliseconds')
gm=[r['graph_mb']*1000 for r in R if r['alg']=='BFS']
lines('mem_kb',1,'f_mem.png','Peak memory','Kilobytes',
      lambda ax: ax.plot(N,gm,'--',color='#777',label='Stored map (all methods)'))

K=json.load(open('counts.json')); u=[r for r in K if r['alg']=='UCS']
fig,axs=plt.subplots(1,3,figsize=(9,2.9))
axs[0].plot(N,[r['gen']/r['n'] for r in R if r['alg']=='BFS'],'-o',color=C['BFS']); logx(axs[0],'BFS successors ÷ n'); axs[0].set_ylim(0,4)
axs[1].plot([r['n'] for r in u],[r['compare']/r['succ']/math.log2(r['n']) for r in u],'-s',color=C['UCS']); logx(axs[1],'UCS comparisons ÷ (N log n)'); axs[1].set_ylim(0,.8)
axs[2].plot(N,[r['gen']/r['n'] for r in R if r['alg']=='IDDFS'],'-^',color=C['IDDFS']); logx(axs[2],'IDDFS successors ÷ n'); axs[2].set_ylim(0,4)
save('f_ratio.png')

# estimated largest hospital for a given planning-time budget (8 GB memory)
last={a:[r for r in R if r['alg']==a][-1] for a in C}; top=last['BFS']['n']
graph=last['BFS']['graph_mb']*1e6/top
def time_limit(a,T):
    c=last[a]['ms']/1000
    if a!='UCS': return top*T/c
    lo,hi=10,1e12
    for _ in range(200):
        m=(lo*hi)**.5
        if c*m*math.log2(m)/(top*math.log2(top))>T: hi=m
        else: lo=m
    return lo
est={a:dict(bytes=graph+(last[a]['mem_kb']*1000/top if a!='IDDFS' else 0)) for a in C}
for a in C:
    est[a]['mem_limit']=8e9/est[a]['bytes']
    for T in (1,10,60): est[a][f't{T}']=time_limit(a,T)
json.dump(est,open('limits.json','w'),indent=1); print(json.dumps(est,indent=1))
T=[10**(x/20) for x in range(-20,48)]
fig,ax=plt.subplots(figsize=(6.4,3.5))
for a in C:
    ax.plot(T,[time_limit(a,t) for t in T],color=C[a],lw=2,label=f'{a}: time limit')
    ax.axhline(est[a]['mem_limit'],color=C[a],ls='--',lw=1.2,label=f'{a}: 8 GB memory limit')
ax.set_xscale('log'); ax.set_yscale('log'); ax.set_xlabel('Planning time allowed (seconds)'); ax.set_ylabel('Largest hospital (states)')
ax.set_title('Which limit is reached first? (estimate)',fontsize=12); ax.grid(alpha=.25); ax.legend(frameon=False,fontsize=9,ncol=2,loc='lower right'); ax.set_ylim(1e4,3e8); save('f_limit.png')

fig,axs=plt.subplots(1,2,figsize=(9,3.1))
for a in ['UCS','IDDFS']:
    axs[0].plot(N,[x/y for x,y in zip(g(a,'ms'),g('BFS','ms'))],marker=M[a],color=C[a],lw=2,label=f'{a} ÷ BFS')
logx(axs[0],'Time relative to BFS'); axs[0].set_ylim(0,12); axs[0].legend(frameon=False,fontsize=10)
axs[1].plot(N,[r['depth']+1 for r in R if r['alg']=='IDDFS'],'-^',color=C['IDDFS'],lw=2,label='Measured path length')
axs[1].plot(N,[math.log(n,3.5)+2 for n in N],'--',color='#777',label='log base 3.5 of n, plus 2')
logx(axs[1],'IDDFS stack grows like log n'); axs[1].set_ylim(0,18); axs[1].legend(frameon=False,fontsize=10)
save('f_relative.png')

fig,ax=plt.subplots(figsize=(6.4,3.6))
for a in C:
    x=g(a,'ms'); y=g(a,'mem_kb')
    ax.plot(x,y,marker=M[a],color=C[a],lw=2,label=a)
    for i,lab in ((0,'1k'),(4,'100k'),(len(N)-1,'2M')): ax.annotate(lab,(x[i],y[i]),textcoords='offset points',xytext=(5,5),fontsize=9,color=C[a])
ax.set_xscale('log'); ax.set_yscale('log'); ax.set_xlabel('Time (ms)'); ax.set_ylabel('Search memory (KB)'); ax.grid(alpha=.25)
ax.set_title('Time and memory together as the hospital grows',fontsize=12); ax.legend(frameon=False,fontsize=10); save('f_trade.png')
