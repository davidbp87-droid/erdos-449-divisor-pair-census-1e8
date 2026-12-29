#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
// r(n)=#{(d1,d2): d1|n,d2|n,d1<d2<2d1}; tau(n); taup(n)=#dyadic buckets occupied
static int primes[100000], np;
static void sieve_primes(int lim){ char *c=calloc(lim+1,1); for(int i=2;i<=lim;i++) if(!c[i]){primes[np++]=i; if((long long)i*i<=lim) for(long long j=1LL*i;j<=lim;j+=i)c[j]=1;} free(c); }
typedef struct{ uint64_t n; uint64_t sum_r,sum_tau,sum_taup; uint64_t cnt_gt[21]; uint64_t first_gt[21]; uint64_t cnt_r0; uint32_t max_r; uint64_t max_r_n; uint32_t best_r,best_tau; uint64_t best_n; uint64_t ford_fail; } Stats;
static void upd(Stats*s,uint64_t n,uint32_t r,uint32_t tau,uint32_t taup){
 s->n=n; s->sum_r+=r; s->sum_tau+=tau; s->sum_taup+=taup; if(r==0)s->cnt_r0++;
 for(int K=0;K<=20;K++) if((uint64_t)r>(uint64_t)K*tau){s->cnt_gt[K]++; if(!s->first_gt[K])s->first_gt[K]=n;}
 if(r>s->max_r){s->max_r=r;s->max_r_n=n;}
 if((uint64_t)r*s->best_tau>(uint64_t)s->best_r*tau){s->best_r=r;s->best_tau=tau;s->best_n=n;}
 if(taup && (uint64_t)(2*r+tau)*taup < (uint64_t)tau*tau) s->ford_fail++;
}
static void print_stats(FILE*f,Stats*s){
 fprintf(f,"{\"N\":%llu,\"sum_r\":%llu,\"sum_tau\":%llu,\"sum_taup\":%llu,\"cnt_r0\":%llu,\"max_r\":%u,\"max_r_n\":%llu,\"best_ratio_r\":%u,\"best_ratio_tau\":%u,\"best_ratio_n\":%llu,\"ford_fail\":%llu,\"cnt_r_gt_Ktau\":[",
 (unsigned long long)s->n,(unsigned long long)s->sum_r,(unsigned long long)s->sum_tau,(unsigned long long)s->sum_taup,(unsigned long long)s->cnt_r0,s->max_r,(unsigned long long)s->max_r_n,s->best_r,s->best_tau,(unsigned long long)s->best_n,(unsigned long long)s->ford_fail);
 for(int K=0;K<=20;K++) fprintf(f,"%s%llu",K?",":"",(unsigned long long)s->cnt_gt[K]);
 fprintf(f,"],\"first_r_gt_Ktau\":[");
 for(int K=0;K<=20;K++) fprintf(f,"%s%llu",K?",":"",(unsigned long long)s->first_gt[K]);
 fprintf(f,"]}\n"); fflush(f);
}
int main(int argc,char**argv){
 uint64_t N=atoll(argv[1]); uint64_t B=argc>2?atoll(argv[2]):1000000;
 const char* ckpt=argc>3?argv[3]:"checkpoint.jsonl";
 sieve_primes((int)sqrt((double)N)+1);
 uint32_t *rem=malloc(B*4); uint8_t *fcnt=calloc(B,1);
 uint32_t *fp=malloc(B*8*4); uint8_t *fe=malloc(B*8);
 FILE*cf=fopen(ckpt,"w");
 Stats s={0}; s.best_tau=1;
 uint32_t divs[4096];
 for(uint64_t lo=1; lo<=N; lo+=B){
  uint64_t hi=lo+B-1; if(hi>N)hi=N; uint64_t m=hi-lo+1;
  for(uint64_t i=0;i<m;i++){rem[i]=lo+i;fcnt[i]=0;}
  for(int pi=0;pi<np;pi++){ uint64_t p=primes[pi]; if(p*p>hi && p>hi) break;
   uint64_t start=(lo+p-1)/p*p;
   for(uint64_t x=start;x<=hi;x+=p){ uint64_t i=x-lo; if(rem[i]%p) continue; int e=0; while(rem[i]%p==0){rem[i]/=p;e++;}
     fp[i*8+fcnt[i]]=p; fe[i*8+fcnt[i]]=e; fcnt[i]++; }
  }
  for(uint64_t i=0;i<m;i++){ uint64_t n=lo+i;
   if(rem[i]>1){ fp[i*8+fcnt[i]]=rem[i]; fe[i*8+fcnt[i]]=1; fcnt[i]++; }
   int nd=1; divs[0]=1;
   for(int j=0;j<fcnt[i];j++){ uint64_t pw=1; int cur=nd;
     for(int e=1;e<=fe[i*8+j];e++){ pw*=fp[i*8+j]; for(int t=0;t<cur;t++) divs[nd++]=divs[t]*pw; } }
   // insertion sort
   for(int a=1;a<nd;a++){uint32_t v=divs[a];int b=a-1;while(b>=0&&divs[b]>v){divs[b+1]=divs[b];b--;}divs[b+1]=v;}
   uint32_t r=0; int ptr=0;
   for(int a=0;a<nd;a++){ if(ptr<a+1)ptr=a+1; while(ptr<nd && divs[ptr]<2ULL*divs[a]) ptr++; r+=ptr-a-1; }
   uint32_t taup=0; int last=-1;
   for(int a=0;a<nd;a++){int k=31-__builtin_clz(divs[a]); if(k!=last){taup++;last=k;}}
   upd(&s,n,r,nd,taup);
  }
  print_stats(cf,&s); print_stats(stdout,&s);
 }
 fclose(cf); return 0;
}
