#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n,K; static long long nodes; static int A[16],found[16];
static int sums[65536]; static int nsums;
static int rec(int start,int depth){
  nodes++;
  if(depth==K){memcpy(found,A,K*sizeof(int));return 1;}
  for(int x=start;x<=n;x++){
    if(depth+(n-x+1)<K) break;
    int newn=nsums; int ok=1;
    // new sums: x + s for s in sums plus x itself (s=0)
    for(int i=-1;i<nsums&&ok;i++){
      int s=(i<0?x:x+sums[i]);
      for(int j=0;j<nsums;j++){int t=sums[j]; if(s%t==0||t%s==0){ok=0;break;}}
      if(!ok)break;
      for(int j=-1;j<i;j++){int t=(j<0?x:x+sums[j]); if(s%t==0||t%s==0){ok=0;break;}}
    }
    if(!ok) continue;
    int old=nsums;
    sums[nsums++]=x; for(int i=0;i<old;i++) sums[nsums++]=x+sums[i];
    A[depth]=x;
    if(rec(x+1,depth+1)) return 1;
    nsums=old;
  }
  return 0;
}
int main(int argc,char**argv){ n=atoi(argv[1]); K=atoi(argv[2]); nodes=0; nsums=0;
  int r=rec(1,0); printf("n=%d k=%d exists=%d nodes=%lld witness=",n,K,r,nodes);
  if(r) for(int i=0;i<K;i++)printf("%d ",found[i]); printf("\n"); }
