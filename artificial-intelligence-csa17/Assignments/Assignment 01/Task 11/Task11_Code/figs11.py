import json, subprocess, matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'Liberation Serif','font.size':12})
TEAL,RED,AMB='#00897F','#C9472F','#E3A21A'
O=json.load(open('results11.json')); S=O['sizes']; A=json.load(open('results9.json'))['average']
B=json.load(open('bfs_table.json')); N=[r['n'] for r in S]; N4=N[:4]
def save(n): plt.tight_layout(); plt.savefig(n,dpi=220,bbox_inches='tight'); plt.close()
def log(ax,t,x,y):
    ax.set_xscale('log'); ax.set_yscale('log'); ax.set_title(t,fontsize=12); ax.set_xlabel(x); ax.set_ylabel(y); ax.grid(alpha=.25)

fig,ax=plt.subplots(figsize=(7,3.7))
for a,c,ls,m in [('BFS',RED,'--','s'),('UCS',AMB,'-.','^'),('IDDFS','#555555',':','d')]:
    ax.plot(N4,[r['ms'] for r in A if r['alg']==a],ls,marker=m,color=c,lw=2,label=a+' (search per request)')
ax.plot(N4,[r['query_us']/1000 for r in S[:4]],'-o',color=TEAL,lw=2.5,label='Stored UCS table (look-up)')
log(ax,'Planning time for one request','States','Milliseconds'); ax.legend(frameon=False,fontsize=10,ncol=2,loc='upper left'); ax.set_ylim(1e-4,1e6); save('f_request.png')

r=S[3]; a9={x['alg']:x['ms']/1000 for x in A if x['n']==1000000}
q=[10**(i/20) for i in range(0,61)]
fig,ax=plt.subplots(figsize=(7,3.6))
ax.plot(q,[a9['UCS']*k for k in q],'-.',color=AMB,lw=2.2,label='UCS per request')
ax.plot(q,[a9['BFS']*k for k in q],'--',color=RED,lw=2.2,label='BFS per request')
ax.plot(q,[r['build_s']+r['query_us']*1e-6*k for k in q],'-',color=TEAL,lw=2.8,label='Build UCS table once, then look up')
for alg,c in [('UCS',AMB),('BFS',RED)]:
    k=r['build_s']/a9[alg]; ax.plot([k],[r['build_s']],'o',color=c,mec='black',ms=8)
    ax.annotate(f'break-even ≈ {k:.0f}' if k>5 else f'break-even ≈ {k:.1f}',(k,r['build_s']),textcoords='offset points',xytext=(2,-18),fontsize=10)
log(ax,'Total planning time, 1,000,000 states','Number of delivery requests','Seconds'); ax.legend(frameon=False,fontsize=10); save('f_break.png')

fig,axs=plt.subplots(1,2,figsize=(8.6,3.1))
b=axs[0].bar([f'{n:,}'.replace(',000,000','M').replace(',000','k') for n in N],[x['worse_pct'] for x in S],color=RED,edgecolor='black')
axs[0].bar_label(b,fmt='%.1f%%',fontsize=10); axs[0].set_ylim(0,30); axs[0].set_title('By hospital size (times 1 to 10)',fontsize=12); axs[0].set_ylabel('Wards where BFS is slower (%)')
W=O['spread']
b=axs[1].bar([str(x['wmax']) for x in W],[x['worse_pct'] for x in W],color=AMB,edgecolor='black',hatch='//')
axs[1].bar_label(b,fmt='%.1f%%',fontsize=10); axs[1].set_ylim(0,32); axs[1].set_title('By largest travel time (100,000 states)',fontsize=12); axs[1].set_xlabel('Times drawn from 1 to this value')
save('f_quality.png')

fig,axs=plt.subplots(1,2,figsize=(8.6,3.1))
axs[0].plot(N,[x['build_s'] for x in S],'-o',color=TEAL,lw=2,label='UCS table'); axs[0].plot(N,[x['build_s'] for x in B],'--s',color=RED,lw=2,label='BFS table')
log(axs[0],'Build time','States','Seconds'); axs[0].legend(frameon=False,fontsize=10)
axs[1].plot(N,[x['table_mb'] for x in S],'-o',color=TEAL,lw=2,label='Stored'); axs[1].plot(N,[x['peak_mb'] for x in S],'--^',color=AMB,lw=2,label='Peak while building')
log(axs[1],'Table memory','States','MB'); axs[1].legend(frameon=False,fontsize=10)
save('f_scale.png')

F='Liberation Serif'
dot=f'''digraph{{fontname="{F}"; nodesep=.35; ranksep=.3; node[fontname="{F}",shape=box,style="rounded,filled",fillcolor="#FBF0D9",color="#00897F",penwidth=1.4,fontsize=13]; edge[fontname="{F}",fontsize=12,color="#00897F"];
 subgraph cluster_a{{label="BUILD (once per map version)";color="#00897F";style=dashed; m[label="Hospital map"]; a[label="Adjacency list"]; u[label="Full Uniform-Cost Search\\nfrom the pharmacy",fillcolor="#00897F",fontcolor=white]; t[label="Table: cost and parent\\nfor every location"]; m->a->u->t;}}
 subgraph cluster_b{{label="SERVE (every request)";color="#C9472F";style=dashed; r[label="Ward requested"]; d[shape=diamond,label="Cost stored?",style=filled]; n[label="Report: no route"]; p[label="Follow parents back\\nand deliver"]; r->d; d->n[label=" no"]; d->p[label=" yes"];}}
 c[label="Corridor closed or opened",fillcolor=white,color="#C9472F"]; t->d[style=dashed,label=" look up"]; c->a[style=dashed,label=" rebuild",constraint=false]; }}'''
subprocess.run(['dot','-Tpng','-Gdpi=220','-o','f_design.png'],input=dot.encode(),check=True)
