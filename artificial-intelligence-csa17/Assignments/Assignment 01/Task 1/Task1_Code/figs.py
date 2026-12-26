import subprocess
from task1 import *
F='Liberation Serif'
def dot(name, src):
    subprocess.run(['dot','-Tpng','-Gdpi=220','-o',name], input=src.encode(), check=True)
base=f'fontname="{F}"; node[fontname="{F}",fontsize=12]; edge[fontname="{F}",fontsize=11,arrowsize=.7];'

dot('peas.png', f'''digraph{{ {base} nodesep=.6; ranksep=.3; node[shape=box,margin="0.16,0.07"];
 s[label="SENSORS\\nlocalisation, obstacle and door sensors"];
 p[style=filled,fillcolor="#e8e8e8",label="AGENT PROGRAM\\nformulate goal and problem,\\nsearch, then execute"];
 a[label="ACTUATORS\\nwheels, lift call, box lock"];
 env[label="ENVIRONMENT\\npharmacy, corridors, lifts, ward doors, staff, patients",width=4.6];
 {{rank=same; s; a;}}
 env->s[label=" percepts"]; s->p; p->a; a->env[label=" actions"]; }}''')

# hospital map, optionally annotated with exploration order
pos={'P':(0,2),'J':(1.4,2),'LA':(2.8,3.2),'LB':(2.8,.8),'A1':(4.2,3.8),'A2':(4.2,2.5),
     'B1':(4.2,1.4),'B2':(4.2,.2),'W1':(5.6,3.8),'W2':(5.6,2.5),'W3':(5.6,1.4),'W4':(5.6,.2)}
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':F})
adj=build_adjacency(EDGES)
def draw(ax, order=None, path=(), fs=12):
    ax.axis('off'); hot=set(zip(path,path[1:]))
    for u,v,w in EDGES:
        (a,b),(c,d)=pos[u],pos[v]; on=(u,v) in hot or (v,u) in hot
        ax.plot([a,c],[b,d],color='black' if on else '#888',lw=3 if on else 1,ls='--' if w in (14,8) else '-',zorder=1)
        t=.62 if w==14 else .5
        ax.text(a+(c-a)*t,b+(d-b)*t,str(w),fontsize=fs-2,ha='center',va='center',bbox=dict(fc='white',ec='none',pad=.6))
    for k,(x,y) in pos.items():
        lab=k if order is None or k not in order else f'{k}\n{order[k]}'
        ax.text(x,y,lab,ha='center',va='center',fontsize=fs-1,zorder=3,
            bbox=dict(boxstyle='circle,pad=0.3',fc='#ddd' if k in('P','W2') else 'white',ec='black',lw=.9))
    ax.set_xlim(-.4,6); ax.set_ylim(-.25,4.25)
fig,ax=plt.subplots(figsize=(6.4,3.2)); draw(ax)
plt.savefig('map.png',dpi=220,bbox_inches='tight'); plt.close()

fig,axs=plt.subplots(3,1,figsize=(6,6.3))
for ax,(name,fn) in zip(axs,[('BFS',bfs),('UCS',ucs),('IDDFS',iddfs)]):
    log=[]; p=fn(adj,'P','W2',log)
    if name=='IDDFS': seq=log[-1][1]
    else: seq=[e[0].split()[0] for e in log]
    if seq[-1]!='W2' and name=='BFS': seq=seq+['W2']
    order={}
    for i,k in enumerate(seq,1): order.setdefault(k,i)
    draw(ax,order,p,11)
    ax.set_title(f'{name}: route time {cost(adj,p)}, {len(p)-1} moves',fontsize=12)
    print(name,seq)
plt.tight_layout(); plt.savefig('order.png',dpi=220,bbox_inches='tight'); plt.close()

# flowcharts
def flow(name, nodes, edges, extra=''):
    s=f'digraph{{ {base} nodesep=.25; ranksep=.22; node[shape=box,margin="0.08,0.03",fontsize=18]; edge[fontsize=16]; {extra}'
    for k,(lab,sh) in nodes.items():
        st={'t':'shape=box,style="rounded,filled",fillcolor="#e8e8e8"','d':'shape=diamond,margin="0.02,0.02"','p':'shape=box'}[sh]
        s+=f'{k}[label="{lab}",{st}];'
    for e in edges:
        s+=f'{e[0]}->{e[1]}'+(f'[label=" {e[2]} "]' if len(e)>2 else '')+';'
    dot(name+".png",s+"}")
flow('f_bfs',{'a':('Start: put pharmacy in FIFO queue','t'),'b':('Queue empty?','d'),'f':('Return FAILURE','t'),
 'c':('Remove front location u','p'),'d':('Unvisited neighbour v of u left?','d'),'e':('Record parent[v] = u','p'),
 'g':('v is the ward?','d'),'h':('Return route','t'),'i':('Add v to back of queue','p')},
 [('a','b'),('b','f','yes'),('b','c','no'),('c','d'),('d','b','no'),('d','e','yes'),('e','g'),('g','h','yes'),('g','i','no'),('i','d')])
flow('f_ucs',{'a':('Start: g(pharmacy) = 0, put in priority queue','t'),'b':('Queue empty?','d'),'f':('Return FAILURE','t'),
 'c':('Remove entry u with smallest g','p'),'s':('Entry out of date?','d'),'g':('u is the ward?','d'),'h':('Return cheapest route','t'),
 'd':('For each neighbour v: new = g(u) + w','p'),'e':('If new < g(v): set g(v), parent[v] = u,\\ninsert v into queue','p')},
 [('a','b'),('b','f','yes'),('b','c','no'),('c','s'),('s','b','yes'),('s','g','no'),('g','h','yes'),('g','d','no'),('d','e'),('e','b')])
flow('f_id',{'a':('Start: limit = 0','t'),'b':('Run DLS(pharmacy, limit)','p'),'c':('Ward found?','d'),'h':('Return route','t'),
 'd':('Was any branch cut off?','d'),'e':('limit = limit + 1','p'),'f':('Return FAILURE','t')},
 [('a','b'),('b','c'),('c','h','yes'),('c','d','no'),('d','e','yes'),('e','b'),('d','f','no')])
